#ifndef REINFORCEMENT
#define REINFORCEMENT

#include "robot.h"
#include "scene.h"
#include "trash.h"
#include <raylib.h>

#define MAX_STATES 10000
#define MAX_ACTIONS ROBOT_ACTION_COUNT

typedef struct {
  float qTable[MAX_STATES][MAX_ACTIONS];

} Agent;

typedef struct {
  Robot robot;

  Trash trashs[TRASH_COUNT];

  Rectangle rechargeStation;
  Rectangle disposalStation;

  Vector2 startingPoint;
} Environment;

typedef struct {
  Vector2 relativePosition;
  TrashState state;
} TrashObservation;

typedef struct {
  Vector2 position;
  float angle;

  float energy;
  int carriedTrashIndex;
} RobotObservation;

typedef struct {
  RobotObservation robot;
  TrashObservation trashs[TRASH_COUNT];
} State;

Agent InitAgent();
Environment InitEnv();

void TrainAgent(Agent *agent, Environment *env);

Vector2 GetRelativePosition(Vector2 robotPosition, float robotAngle,
                            Vector2 trashPosition);

#endif
