#include "../includes/reinforcement.h"
#include "../includes/robot.h"
#include "../includes/trash.h"
#include <math.h>
#include <raylib.h>
#include <raymath.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void InitAgent(Agent *agent) {
  memset(agent->qTable, 0, sizeof(agent->qTable));

  agent->explorationRate = INITIAL_EXPLORATION_RATE;
  agent->learningRate = 0.1f;
  agent->discountFactor = 0.9f;
  agent->episode = 0;
  agent->mode = AGENT_NONE;
}

Environment InitEnv(void) {
  Environment env = {0};

  env.robot = InitRobot();
  InitTrash(env.trash);

  return env;
}

RobotAction ChooseAction(Agent *agent, const int stateIndex) {

  float random = (float)rand() / (float)RAND_MAX;

  // EXPLORATION
  if (random < agent->explorationRate) {
    agent->mode = AGENT_EXPLORATION;
    return rand() % MAX_ACTIONS;
  }

  // EXPLOTATION
  int bestAction = 0;
  agent->mode = AGENT_EXPLOITATION;

  for (int i = 1; i < MAX_ACTIONS; i++) {
    if (agent->qTable[stateIndex][i] > agent->qTable[stateIndex][bestAction]) {
      bestAction = i;
    }
  }

  return bestAction;
}

Vector2 GetRectangleCenter(Rectangle rec) {
  return (Vector2){
      .x = rec.x + (rec.width / 2),
      .y = rec.y + (rec.height / 2),
  };
}

State GetState(const Environment env) {

  Robot robot = {
      .angle = env.robot.angle,
      .position = env.robot.position,
      .energy = env.robot.energy,
      .carriedTrashIndex = env.robot.carriedTrashIndex,
  };

  State state = {
      .robot = robot,
  };

  // TRASH RELATIVE POSITIONS
  for (int i = 0; i < TRASH_COUNT; i++) {
    if (env.trash[i].state == TRASH_DISPOSED)
      continue;

    state.trash[i].position = GetRelativePosition(
        env.robot.position, env.robot.angle, env.trash[i].position);

    state.trash[i].state = env.trash[i].state;
  }

  state.rechargeRelativePosition =
      GetRelativePosition(env.robot.position, env.robot.angle,
                          GetRectangleCenter(env.rechargeStation));

  state.disposalRelativePosition =
      GetRelativePosition(env.robot.position, env.robot.angle,
                          GetRectangleCenter(env.disposalStation));

  return state;
}

bool ImportTrain(Agent *agent, const char *file) {

  FILE *train = fopen(file, "r");

  if (train == NULL) {
    perror("Erro ao abrir arquivo de treinamento");
    return false;
  }

  if (fscanf(train, "%d\n%f\n%f\n%f\n", &agent->episode,
             &agent->explorationRate, &agent->learningRate,
             &agent->discountFactor) != 4) {
    fclose(train);
    return false;
  }

  for (int i = 0; i < MAX_STATES; i++) {
    for (int j = 0; j < ROBOT_ACTION_COUNT; j++) {

      if (fscanf(train, "%f", &agent->qTable[i][j]) != 1) {
        fclose(train);
        return false;
      }
    }
  }

  fclose(train);

  return true;
}

bool ExportTrain(const Agent *agent, const char *file) {

  FILE *train = fopen(file, "w");

  if (train == NULL) {
    perror("Erro ao criar arquivo de treinamento");
    return false;
  }

  fprintf(train, "%d\n%f\n%f\n%f\n", agent->episode, agent->explorationRate,
          agent->learningRate, agent->discountFactor);

  for (int i = 0; i < MAX_STATES; i++) {
    for (int j = 0; j < ROBOT_ACTION_COUNT; j++) {
      fprintf(train, "%f ", agent->qTable[i][j]);
    }
    fprintf(train, "\n");
  }

  fclose(train);
  return true;
}

void TrainAgent(Agent *agent, Environment *env) {
  float deltaTime = GetFrameTime();
  // HandleRobotInput(&env->robot);

  if (IsEpisodeFinished(env)) {
    agent->explorationRate *= EXPLORATION_DECAY;

    if (agent->explorationRate < MIN_EXPLORATION_RATE)
      agent->explorationRate = MIN_EXPLORATION_RATE;

    agent->episode++;
    if (agent->episode % 20000 == 0) {
      if (!ExportTrain(agent, "train.agent")) {
        printf("[ERROR] Train Export\n");
      }
    }

    *env = InitEnv();
  }

  State currentState = GetState(*env);

  // REMOVER
  float menorValor = INFINITY;
  int menorIdx = 0;
  for (int i = 0; i < TRASH_COUNT; i++) {
    Vector2 vec = currentState.trash[i].position;
    float distance = Vector2Length(vec);

    if (distance < menorValor) {
      menorValor = distance;
      menorIdx = i;
    }

    env->trash[i].active = 0;
  }

  env->trash[menorIdx].active = 1;

  // END REMOVER

  int stateIndex = CalculateStateIndex(currentState);

  RobotAction action = ChooseAction(agent, stateIndex);

  env->robot.action = action;

  UpdateRobot(&env->robot, deltaTime);
  UpdateRobotTrashInteraction(&env->robot, env->trash);

  State nextState = GetState(*env);

  float reward = CalculateReward(currentState, nextState, action);

  UpdateQTable(agent, currentState, env->robot.action, reward, nextState);
}

void UpdateQTable(Agent *agent, const State currentState,
                  const RobotAction action, const float reward,
                  const State nextState) {
  int currentStateID = CalculateStateIndex(currentState);
  int nextStateID = CalculateStateIndex(nextState);

  float currentQ = agent->qTable[currentStateID][action];

  float maxNextQ = agent->qTable[nextStateID][0];

  for (int i = 1; i < MAX_ACTIONS; i++) {
    if (agent->qTable[nextStateID][i] > maxNextQ) {
      maxNextQ = agent->qTable[nextStateID][i];
    }
  }

  agent->qTable[currentStateID][action] =
      currentQ + agent->learningRate *
                     (reward + agent->discountFactor * maxNextQ - currentQ);
}

Vector2 GetRelativePosition(Vector2 robotPosition, float robotAngle,
                            Vector2 targetPosition) {
  float dx = targetPosition.x - robotPosition.x;
  float dy = targetPosition.y - robotPosition.y;

  float angle = robotAngle * DEG2RAD;

  Vector2 relativePosition = {
      .x = dx * cosf(angle) + dy * sinf(angle),
      .y = -dx * sinf(angle) + dy * cosf(angle),
  };

  return relativePosition;
}

float CalculateReward(const State currentState, const State nextState,
                      const RobotAction action) {
  float reward = 0.0f;

  if (action == ROBOT_ACTION_GRAB) {
    // robo ja tem lixo e tenta pegar -> PENALIDADE
    if (currentState.robot.carriedTrashIndex != -1)
      reward += PENALTY_ALREADY_CARRYING_TRASH;
    // robo não carrega lixo e está acima de um lixo -> RECOMPENSA
    else if (currentState.robot.carriedTrashIndex == -1 &&
             IsRobotInsideTrash(&currentState.robot, currentState.trash) != -1)
      reward += REWARD_GRAB;
    // robo não carrega lixo e não está acima de um lixo -> PENALIDADE
    else if (currentState.robot.carriedTrashIndex == -1 &&
             IsRobotInsideTrash(&currentState.robot, currentState.trash) == -1)
      reward += PENALTY_EMPTY_GRAB;

  } else if (action == ROBOT_ACTION_IDLE) {
    // robo está parado e tem lixo para pegar -> PENALIDADE
    if (!AreAllTrashDisposed(currentState.trash)) {
      reward += PENALTY_IDLE_WITH_TRASH;
    }
    // robo está parado e não tem lixo -> RECOMPENSA
    else {
      reward += REWARD_IDLE_ALL_DISPOSED;
    }
  } else if (action == ROBOT_ACTION_BACKWARD ||
             action == ROBOT_ACTION_FORWARD ||
             action == ROBOT_ACTION_ROTATE_LEFT ||
             action == ROBOT_ACTION_ROTATE_RIGHT) {

    float currentTrashDistance = INFINITY;
    int nearestTrashIndex = -1;

    for (int i = 0; i < TRASH_COUNT; i++) {
      if (currentState.trash[i].state != TRASH_ACTIVE)
        continue;

      Vector2 trashRelativePosition = currentState.trash[i].position;
      float trashDistance = Vector2Length(trashRelativePosition);

      if (trashDistance < currentTrashDistance) {
        currentTrashDistance = trashDistance;
        nearestTrashIndex = i;
      }
    }

    if (nearestTrashIndex != -1) {
      // se o robô se mover (frente ou trás), verificar se houve aproximação
      if (action == ROBOT_ACTION_BACKWARD || action == ROBOT_ACTION_FORWARD) {
        float nextTrashDistance =
            Vector2Length(nextState.trash[nearestTrashIndex].position);

        if (nextTrashDistance < currentTrashDistance) {
          reward += REWARD_APPROACH_TRASH;
        } else {
          reward += PENALTY_NOT_APPROACHING_TRASH;
        }
      }
      // se o robô mudar o ângulo (direita ou esquerda), verificar alinhamento
      // com o lixo mais proximo
      else if (action == ROBOT_ACTION_ROTATE_LEFT ||
               action == ROBOT_ACTION_ROTATE_RIGHT) {

        Vector2 robotForward = {1.0f, 0.0f};

        Vector2 currentTarget = currentState.trash[nearestTrashIndex].position;
        if (Vector2Length(currentTarget) > 0.0f)
          currentTarget = Vector2Normalize(currentTarget);
        float currentAlignment = Vector2DotProduct(robotForward, currentTarget);

        Vector2 nextDirection = {cosf(nextState.robot.angle * DEG2RAD),
                                 sinf(nextState.robot.angle * DEG2RAD)};

        Vector2 nextTarget = nextState.trash[nearestTrashIndex].position;
        if (Vector2Length(nextTarget) > 0.0f)
          nextTarget = Vector2Normalize(nextTarget);
        float nextAlignment = Vector2DotProduct(nextDirection, nextTarget);

        if (nextAlignment > currentAlignment)
          reward += REWARD_APPROACH_TRASH;
        else
          reward += PENALTY_NOT_APPROACHING_TRASH;
      }
    }
  } else if (action == ROBOT_ACTION_RECHARGE) {
    // se esta tentando carregar e está dentro da area de carregamento
    if (IsRobotInsideRechargeArea(&currentState.robot)) {
      reward += REWARD_RECHARGE;
    }
    // se está tentando carregar e não está na área de carregamento
    else {
      reward += PENALTY_INVALID_ACTION;
    }
  } else if (action == ROBOT_ACTION_RELEASE) {
    // se está tentando soltar o lixo, está na zona de descarte
    if (IsRobotInsideDisposal(&currentState.robot)) {
      // e está carregando lixo
      if (currentState.robot.carriedTrashIndex != -1)
        reward += REWARD_DISPOSE;
      // e está sem lixo
      else
        reward += PENALTY_EMPTY_DISPOSE;
    }
    // se está tentando soltar o lixo e não está na zona de descarte
    else {
      reward += PENALTY_INVALID_ACTION;
    }
  }

  return reward;
}

bool AreAllTrashDisposed(const Trash trash[TRASH_COUNT]) {
  for (int i = 0; i < TRASH_COUNT; i++) {
    if (trash[i].state == TRASH_ACTIVE)
      return false;
  }

  return true;
}

bool IsEpisodeFinished(const Environment *env) {
  return env->robot.energy <= 0 || AreAllTrashDisposed(env->trash);
}

int CalculateRelativeDirection(Vector2 relativePosition) {
  float distance = Vector2Length(relativePosition);

  // Robô está em cima do lixo
  if (distance < TRASH_RADIUS)
    return 8;

  float angle = atan2f(relativePosition.y, relativePosition.x) * RAD2DEG;

  if (angle < 0)
    angle += 360.0f;

  return (int)floorf(angle / 45.0f);
}

int GetNearestTrashDirection(const State *state) {
  float minDistance = INFINITY;
  int nearestDirection = RELATIVE_ON_TRASH;

  for (int i = 0; i < TRASH_COUNT; i++) {
    if (state->trash[i].state != TRASH_ACTIVE)
      continue;

    Vector2 relativePosition = state->trash[i].position;

    float distance = Vector2Length(relativePosition);

    if (distance < minDistance) {
      minDistance = distance;
      nearestDirection = CalculateRelativeDirection(relativePosition);
    }
  }

  return nearestDirection;
}

int CalculateStateIndex(const State state) {
  int chunkPositionX = floorf(state.robot.position.x / CHUNK_WIDTH);
  int chunkPositionY = floorf(state.robot.position.y / CHUNK_HEIGHT);

  int energyLevel = floorf(state.robot.energy / (100 / MAX_ENERGY_LEVEL));
  if (energyLevel >= MAX_ENERGY_LEVEL)
    energyLevel -= 1;

  int direction = floorf(state.robot.angle / (360 / MAX_ROBOT_DIRECTIONS));
  if (direction >= MAX_ROBOT_DIRECTIONS)
    direction = 0;

  int trashRelativeDirection = GetNearestTrashDirection(&state);
  int disposalRelativeDirection =
      CalculateRelativeDirection(state.disposalRelativePosition);
  int rechargeRelativeDirection =
      CalculateRelativeDirection(state.rechargeRelativePosition);

  int carrying = (state.robot.carriedTrashIndex != -1) ? 1 : 0;

  int stateIndex = chunkPositionX;

  stateIndex = stateIndex * SCREEN_HEIGHT_CHUNKS + chunkPositionY;
  stateIndex = stateIndex * MAX_ROBOT_DIRECTIONS + direction;
  stateIndex = stateIndex * MAX_ENERGY_LEVEL + energyLevel;
  stateIndex = stateIndex * MAX_CARRYING_STATES + carrying;
  stateIndex =
      stateIndex * MAX_ROBOT_RELATIVE_TRASH_DIRECTION + trashRelativeDirection;
  stateIndex = stateIndex * MAX_ROBOT_RELATIVE_DISPOSAL_DIRECTION +
               disposalRelativeDirection;

  stateIndex = stateIndex * MAX_ROBOT_RELATIVE_RECHARGE_DIRECTION +
               rechargeRelativeDirection;

  return stateIndex;
}
