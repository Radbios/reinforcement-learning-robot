#ifndef REINFORCEMENT_H
#define REINFORCEMENT_H

#include "robot.h"
#include "scene.h"
#include "trash.h"
#include <raylib.h>

#define MAX_EPISODES 10000

#define SCREEN_WIDTH_CHUNKS 40
#define SCREEN_HEIGHT_CHUNKS 20

#define CHUNK_WIDTH (SCREEN_WIDTH / SCREEN_WIDTH_CHUNKS)
#define CHUNK_HEIGHT (SCREEN_HEIGHT / SCREEN_HEIGHT_CHUNKS)

#define RELATIVE_FRONT 0
#define RELATIVE_FRONT_RIGHT 1
#define RELATIVE_RIGHT 2
#define RELATIVE_BACK_RIGHT 3
#define RELATIVE_BACK 4
#define RELATIVE_BACK_LEFT 5
#define RELATIVE_LEFT 6
#define RELATIVE_FRONT_LEFT 7
#define RELATIVE_ON_TRASH 8

#define MAX_ENERGY_LEVEL 4 // 25% - 50% - 75% - 100%
#define MAX_CARRYING_STATES 2 // true or false
#define MAX_ROBOT_DIRECTIONS  8                 // 360 / 45
                                                //
#define MAX_ROBOT_RELATIVE_TRASH_DIRECTION 9    // 360 / 45
#define MAX_ROBOT_RELATIVE_DISPOSAL_DIRECTION 9 // 360 / 45
#define MAX_ROBOT_RELATIVE_RECHARGE_DIRECTION 9 // 360 / 45

#define REWARD_GRAB 20.0f
#define REWARD_DISPOSE 50.0f
#define REWARD_RECHARGE 10.0f

#define PENALTY_ALREADY_CARRYING_TRASH -10.0f
#define PENALTY_EMPTY_GRAB -40.0f
#define PENALTY_EMPTY_DISPOSE -10.0f
#define PENALTY_NO_ENERGY -50.0f
#define PENALTY_INVALID_ACTION -5.0f

#define PENALTY_IDLE_WITH_TRASH -2.0f
#define REWARD_IDLE_ALL_DISPOSED 100.0f

#define REWARD_APPROACH_TRASH 20.0f
#define PENALTY_NOT_APPROACHING_TRASH -2.0f

#define INITIAL_EXPLORATION_RATE 0.1f
#define MIN_EXPLORATION_RATE 0.01f
#define EXPLORATION_DECAY 0.999995f

#define MAX_STATES                                                             \
  (SCREEN_WIDTH_CHUNKS * SCREEN_HEIGHT_CHUNKS * MAX_ROBOT_DIRECTIONS *         \
   MAX_ENERGY_LEVEL * MAX_CARRYING_STATES *                                    \
   MAX_ROBOT_RELATIVE_TRASH_DIRECTION *                                        \
   MAX_ROBOT_RELATIVE_DISPOSAL_DIRECTION *                                     \
   MAX_ROBOT_RELATIVE_RECHARGE_DIRECTION)

#define MAX_ACTIONS ROBOT_ACTION_COUNT

typedef enum { AGENT_NONE, AGENT_EXPLORATION, AGENT_EXPLOITATION } AgentMode;

typedef struct Agent {
  float qTable[MAX_STATES][MAX_ACTIONS];

  float explorationRate;
  float learningRate;
  float discountFactor;

  int episode;
  AgentMode mode;
} Agent;

typedef struct {
  Robot robot;

  Trash trash[TRASH_COUNT];

  Rectangle rechargeStation;
  Rectangle disposalStation;
} Environment;

typedef struct {
  Robot robot;
  Trash trash[TRASH_COUNT];

  Vector2 rechargeRelativePosition;
  Vector2 disposalRelativePosition;
} State;

bool ExportTrain(const Agent *agent, const char *file);
bool ImportTrain(Agent *agent, const char *file);

void InitAgent(Agent *agent);
Environment InitEnv();
State GetState(const Environment env);
int CalculateStateIndex(const State state);

RobotAction ChooseAction(Agent *agent, const int stateIndex);
float CalculateReward(const State currentState, const State nextState,
                      const RobotAction action);
void TrainAgent(Agent *agent, Environment *env);
void UpdateQTable(Agent *agent, const State currentState,
                  const RobotAction action, const float reward,
                  const State nextState);

Vector2 GetRelativePosition(Vector2 robotPosition, float robotAngle,
                            Vector2 targetPosition);

bool AreAllTrashDisposed(const Trash trash[TRASH_COUNT]);
bool IsEpisodeFinished(const Environment *env);

#endif
