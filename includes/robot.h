#ifndef ROBOT_H
#define ROBOT_H

#include "raylib.h"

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

#endif
