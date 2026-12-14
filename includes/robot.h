#ifndef ROBOT_H
#define ROBOT_H

#include "raylib.h"

#define STARTING_POINT {200, 200}

#define MOVEMENT_ENERGY_COST 10.0f
#define IDLE_ENERGY_COST 0.2f
#define GRAB_ENERGY_COST 0.2f
#define RELEASE_ENERGY_COST 0.03f
#define RECHARGE_RATE 2.0f
#define ROTATION_SPEED 180.0f

typedef enum {
  ROBOT_ACTION_IDLE,
  ROBOT_ACTION_FORWARD,
  ROBOT_ACTION_BACKWARD,
  ROBOT_ACTION_ROTATE_LEFT,
  ROBOT_ACTION_ROTATE_RIGHT,
  ROBOT_ACTION_GRAB,
  ROBOT_ACTION_RELEASE,
  ROBOT_ACTION_RECHARGE,
  ROBOT_ACTION_COUNT
} RobotAction;

typedef enum {
  ROBOT_ENERGY_VERY_LOW,
  ROBOT_ENERGY_LOW,
  ROBOT_ENERGY_MEDIUM,
  ROBOT_ENERGY_HIGHT,
  ROBOT_ENERGY_COUNT,
} RobotEnergy;

typedef struct {
  Vector2 position;

  Vector2 size;
  Color color;

  float velocity;
  float speed;
  float rotation;
  float angle;
  RobotAction action;

  float energy;
  float maxEnergy;

  int carriedTrashIndex;
} Robot;

Robot InitRobot(void);
void UpdateRobot(Robot *robot, float deltaTime);
void DrawRobot(const Robot *robot);
void HandleRobotInput(Robot *robot);
void KeepRobotInsideScreen(Robot *robot, int screenWidth, int screenHeight);
void UpdateRobotEnergy(Robot *robot, float deltaTime);
RobotEnergy GetRobotLevelEnergy(const Robot *robot);

#endif
