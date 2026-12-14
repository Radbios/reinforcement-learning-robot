#ifndef REINFORCEMENT_H
#define REINFORCEMENT_H

#include "robot.h"
#include "scene.h"
#include "trash.h"
#include <raylib.h>

#define MAX_ENERGY_LEVEL ROBOT_ENERGY_COUNT      // 25% - 50% - 75% - 100%
#define MAX_CARRYING_STATES 2                    // true or false
#define MAX_ROBOT_DIRECTIONS 8                   // 360 / 45
#define MAX_ROBOT_RELATIVE_TRASH_DIRECTIONS 9    // (360 / 45) + 1 (on target)
#define MAX_ROBOT_RELATIVE_DISPOSAL_DIRECTIONS 9 // (360 / 45) + 1 (on target)
#define MAX_ROBOT_RELATIVE_RECHARGE_DIRECTIONS 9 // (360 / 45) + 1 (on target)

#define MAX_STATES                                                             \
  (MAX_ROBOT_DIRECTIONS * MAX_ENERGY_LEVEL * MAX_CARRYING_STATES *             \
   MAX_ROBOT_RELATIVE_TRASH_DIRECTIONS *                                       \
   MAX_ROBOT_RELATIVE_DISPOSAL_DIRECTIONS *                                    \
   MAX_ROBOT_RELATIVE_RECHARGE_DIRECTIONS)

#define MAX_ACTIONS ROBOT_ACTION_COUNT

#define REWARD_GRAB 40.0f
#define REWARD_DISPOSE 50.0f
#define REWARD_RECHARGE 10.0f
#define REWARD_IDLE_ALL_DISPOSED 100.0f
#define REWARD_APPROACH_TARGET 20.0f
#define REWARD_ALIGN_TARGET 20.0f
#define REWARD_APPROACH_TARGET_CRITICAL  50.0f
#define REWARD_APPROACH_TARGET_LOW       20.0f
#define REWARD_APPROACH_TARGET_MEDIUM    10.0f
#define REWARD_APPROACH_TARGET_HIGH       0.0f

#define PENALTY_FAR_TARGET_CRITICAL     -50.0f
#define PENALTY_FAR_TARGET_LOW          -20.0f
#define PENALTY_FAR_TARGET_MEDIUM       -10.0f
#define PENALTY_FAR_TARGET_HIGH           0.0f
#define PENALTY_ALREADY_CARRYING_TRASH -10.0f
#define PENALTY_EMPTY_GRAB -40.0f
#define PENALTY_EMPTY_DISPOSE -10.0f
#define PENALTY_NOT_IN_DISPOSE_AREA -50.0f
#define PENALTY_NO_ENERGY -50.0f
#define PENALTY_INVALID_ACTION -5.0f
#define PENALTY_IDLE_WITH_TRASH -10.0f
#define PENALTY_NOT_APPROACHING_TARGET -30.0f
#define PENALTY_NOT_ALIGN_TARGET -30.0f

#define INITIAL_EXPLORATION_RATE 0.95f
#define MIN_EXPLORATION_RATE 0.01f
#define EXPLORATION_DECAY 0.999995f

typedef enum { AGENT_NONE, AGENT_EXPLORATION, AGENT_EXPLOITATION } AgentMode;

typedef enum {
  DIRECTION_FRONT,
  DIRECTION_FRONT_RIGHT,
  DIRECTION_RIGHT,
  DIRECTION_BACK_RIGHT,
  DIRECTION_BACK,
  DIRECTION_BACK_LEFT,
  DIRECTION_LEFT,
  DIRECTION_FRONT_LEFT,
  DIRECTION_ON_TARGET,
} Direction;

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
int CalculateStateIndex(const State *state);

RobotAction ChooseAction(Agent *agent, const int stateIndex);
float CalculateReward(const State currentState, const State nextState,
                      const RobotAction action);
void TrainAgent(Agent *agent, Environment *env);
void UpdateQTable(Agent *agent, const State currentState,
                  const RobotAction action, const float reward,
                  const State nextState);

Vector2 GetRelativePosition(Vector2 robotPosition, float robotAngle,
                            Vector2 targetPosition);

bool AreAllTrashNotDisposed(const Trash trash[TRASH_COUNT]);
bool IsEpisodeFinished(const Environment *env);

#endif
