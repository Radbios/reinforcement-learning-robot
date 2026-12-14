#include "../includes/reinforcement.h"
#include "../includes/robot.h"
#include "../includes/trash.h"
#include "../includes/utils.h"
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

  env.rechargeStation = (Rectangle){.x = RECHARGE_X,
                                    .y = RECHARGE_Y,
                                    .width = RECHARGE_WIDTH,
                                    .height = RECHARGE_HEIGHT};

  env.disposalStation = (Rectangle){.x = DISPOSAL_X,
                                    .y = DISPOSAL_Y,
                                    .width = DISPOSAL_WIDTH,
                                    .height = DISPOSAL_HEIGHT};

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
    *env = InitEnv();
  }

  State currentState = GetState(*env);

  int stateIndex = CalculateStateIndex(&currentState);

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
  int currentStateID = CalculateStateIndex(&currentState);
  int nextStateID = CalculateStateIndex(&nextState);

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

float GetApproachReward(RobotEnergy energy) {
  switch (energy) {
  case ROBOT_ENERGY_VERY_LOW:
    return REWARD_APPROACH_TARGET_CRITICAL;

  case ROBOT_ENERGY_LOW:
    return REWARD_APPROACH_TARGET_LOW;

  case ROBOT_ENERGY_MEDIUM:
    return REWARD_APPROACH_TARGET_MEDIUM;

  case ROBOT_ENERGY_HIGHT:
    return REWARD_APPROACH_TARGET_HIGH;

  default:
    return 0.0f;
  }
}

float GetFarTargetPenalty(RobotEnergy energy) {
  switch (energy) {
  case ROBOT_ENERGY_VERY_LOW:
    return PENALTY_FAR_TARGET_CRITICAL;

  case ROBOT_ENERGY_LOW:
    return PENALTY_FAR_TARGET_LOW;

  case ROBOT_ENERGY_MEDIUM:
    return PENALTY_FAR_TARGET_MEDIUM;

  case ROBOT_ENERGY_HIGHT:
    return PENALTY_FAR_TARGET_HIGH;

  default:
    return 0.0f;
  }
}

float CalculateReward(const State currentState, const State nextState,
                      const RobotAction action) {
  float reward = 0.0f;

  if (action == ROBOT_ACTION_GRAB) {
    // robo ja tem lixo e tenta pegar -> PENALIDADE
    if (currentState.robot.carriedTrashIndex != -1)
      reward += PENALTY_ALREADY_CARRYING_TRASH;
    // robo esta carregando lixo no proximo estado -> RECOMPENSA
    else if (nextState.robot.carriedTrashIndex != -1)
      reward += REWARD_GRAB;
    // robo não carrega lixo e não está acima de um lixo -> PENALIDADE
    else
      reward += PENALTY_EMPTY_GRAB;

  } else if (action == ROBOT_ACTION_RELEASE) {
    // se está tentando soltar o lixo, está na zona de descarte
    if (IsRobotInsideDisposal(&currentState.robot)) {
      // e está carregando lixo
      if (currentState.robot.carriedTrashIndex != -1 &&
          nextState.robot.carriedTrashIndex == -1)
        reward += REWARD_DISPOSE;
      // e está sem lixo
      else
        reward += PENALTY_EMPTY_DISPOSE;
    }
    // se está tentando soltar o lixo e não está na zona de descarte
    else {
      reward += PENALTY_INVALID_ACTION;
    }
  } else if (action == ROBOT_ACTION_IDLE) {
    // robo está parado e tem lixo para pegar -> PENALIDADE
    if (AreAllTrashNotDisposed(currentState.trash))
      reward += PENALTY_IDLE_WITH_TRASH;
    // robo está parado e não tem lixo -> RECOMPENSA
    else
      reward += REWARD_IDLE_ALL_DISPOSED;
  } else if (action == ROBOT_ACTION_BACKWARD ||
             action == ROBOT_ACTION_FORWARD ||
             action == ROBOT_ACTION_ROTATE_LEFT ||
             action == ROBOT_ACTION_ROTATE_RIGHT) {

    // posição inicial do robo: estacão de carregamento
    Vector2 currentTargetPosition = currentState.rechargeRelativePosition;
    Vector2 nextTargetPosition = nextState.rechargeRelativePosition;

    // float currentTargetDistance = Vector2Length(currentTargetPosition);
    // float nextTargetDistance = Vector2Length(nextTargetPosition);
    // RobotEnergy currentEnergy = GetRobotLevelEnergy(&currentState.robot);
    // if (nextTargetDistance < currentTargetDistance)
    //   reward += GetApproachReward(currentEnergy);
    // else
    //   reward += GetFarTargetPenalty(currentEnergy);

    // robo está carregando lixo, ele deve ir para estação de lixo
    if (currentState.robot.carriedTrashIndex != -1) {
      currentTargetPosition = currentState.disposalRelativePosition;
      nextTargetPosition = nextState.disposalRelativePosition;
    }
    // robo não está carregando lixo, ele deve ir ao lixo mais proximo à ele
    else {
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
        currentTargetPosition = currentState.trash[nearestTrashIndex].position;
        nextTargetPosition = nextState.trash[nearestTrashIndex].position;
      }
    }

    // se o robô se mover (frente ou trás), verificar se houve aproximação ao
    // alvo
    if (action == ROBOT_ACTION_BACKWARD || action == ROBOT_ACTION_FORWARD) {
      float currentTargetDistance = Vector2Length(currentTargetPosition);
      float nextTargetDistance = Vector2Length(nextTargetPosition);
      if (nextTargetDistance < currentTargetDistance)
        reward += REWARD_APPROACH_TARGET;
      else
        reward += PENALTY_NOT_APPROACHING_TARGET;
    }
    // se o robô mudar o ângulo (direita ou esquerda), verificar alinhamento ao
    // alvo
    else if (action == ROBOT_ACTION_ROTATE_LEFT ||
             action == ROBOT_ACTION_ROTATE_RIGHT) {

      Vector2 robotForward = {1.0f, 0.0f};

      Vector2 currentTarget = currentTargetPosition;

      if (Vector2Length(currentTarget) > 0.0f)
        currentTarget = Vector2Normalize(currentTarget);

      float currentAlignment = Vector2DotProduct(robotForward, currentTarget);

      Vector2 nextTarget = nextTargetPosition;
      if (Vector2Length(nextTarget) > 0.0f)
        nextTarget = Vector2Normalize(nextTarget);
      float nextAlignment = Vector2DotProduct(robotForward, nextTarget);

      if (nextAlignment > currentAlignment)
        reward += REWARD_ALIGN_TARGET;
      else
        reward += PENALTY_NOT_ALIGN_TARGET;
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
  }

  return reward;
}

bool AreAllTrashNotDisposed(const Trash trash[TRASH_COUNT]) {
  for (int i = 0; i < TRASH_COUNT; i++) {
    if (trash[i].state != TRASH_DISPOSED)
      return true;
  }

  return false;
}

bool IsEpisodeFinished(const Environment *env) {
  return env->robot.energy <= 0 || !AreAllTrashNotDisposed(env->trash);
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
  Direction nearestDirection = DIRECTION_ON_TARGET;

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

int CalculateStateIndex(const State *state) {
  RobotEnergy energyLevel = GetRobotLevelEnergy(&state->robot);

  if (energyLevel >= MAX_ENERGY_LEVEL)
    energyLevel = MAX_ENERGY_LEVEL - 1;

  int direction = floorf(state->robot.angle / (360.0f / MAX_ROBOT_DIRECTIONS));

  if (direction >= MAX_ROBOT_DIRECTIONS)
    direction = 0;

  int trashRelativeDirection = GetNearestTrashDirection(state);

  int disposalRelativeDirection =
      CalculateRelativeDirection(state->disposalRelativePosition);

  int rechargeRelativeDirection =
      CalculateRelativeDirection(state->rechargeRelativePosition);

  int carrying = (state->robot.carriedTrashIndex != -1) ? 1 : 0;

  int stateIndex = direction;

  stateIndex = stateIndex * MAX_ENERGY_LEVEL + energyLevel;
  stateIndex = stateIndex * MAX_CARRYING_STATES + carrying;
  stateIndex =
      stateIndex * MAX_ROBOT_RELATIVE_TRASH_DIRECTIONS + trashRelativeDirection;
  stateIndex = stateIndex * MAX_ROBOT_RELATIVE_DISPOSAL_DIRECTIONS +
               disposalRelativeDirection;
  stateIndex = stateIndex * MAX_ROBOT_RELATIVE_RECHARGE_DIRECTIONS +
               rechargeRelativeDirection;

  return stateIndex;
}
