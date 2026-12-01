#include "../includes/robot.h"
#include "../includes/scene.h"
#include "../includes/trash.h"

#include "raymath.h"

#define MOVEMENT_ENERGY_COST 2.0f
#define IDLE_ENERGY_COST 0.2f
#define GRAB_ENERGY_COST 5.0f
#define RELEASE_ENERGY_COST 3.0f
#define RECHARGE_RATE 20.0f
#define ROTATION_SPEED 180.0f

Robot InitRobot(void) {
  Robot robot = {.position = {700.0f, 300.0f},
                 .velocity = 0.0f,
                 .size = {40.0f, 40.0f},
                 .color = BLACK,
                 .speed = 200.0f,
                 .rotation = 0.0f,
                 .angle = 0.0f,
                 .energy = 50.0f,
                 .maxEnergy = 100.0f,
                 .carriedTrashIndex = -1,
                 .action = ROBOT_ACTION_IDLE};

  return robot;
}

void UpdateRobot(Robot *robot, float deltaTime) {
  robot->velocity = 0.0f;
  robot->rotation = 0.0f;

  if (robot->action == ROBOT_ACTION_RECHARGE &&
      IsRobotInsideRechargeArea(robot)) {
    robot->velocity = 0.0f;
  }

  if (robot->energy > 0.0f) {
    if (robot->action == ROBOT_ACTION_ROTATE_RIGHT)
      robot->rotation += 1.0f;
    if (robot->action == ROBOT_ACTION_ROTATE_LEFT)
      robot->rotation -= 1.0f;
    if (robot->action == ROBOT_ACTION_FORWARD)
      robot->velocity += 1.0f;
    if (robot->action == ROBOT_ACTION_BACKWARD)
      robot->velocity -= 1.0f;

    robot->angle += robot->rotation * ROTATION_SPEED * deltaTime;
    robot->angle = fmodf(robot->angle + 360.0f, 360.0f);

    Vector2 direction = {cosf(robot->angle * DEG2RAD),
                         sinf(robot->angle * DEG2RAD)};
    Vector2 movement = Vector2Scale(direction, robot->velocity * robot->speed);

    robot->position =
        Vector2Add(robot->position, Vector2Scale(movement, deltaTime));
  }

  KeepRobotInsideScreen(robot, SCREEN_WIDTH, SCREEN_HEIGHT);
  UpdateRobotEnergy(robot, deltaTime);
}

void DrawRobot(const Robot *robot) {
  Rectangle body = {robot->position.x, robot->position.y, robot->size.x,
                    robot->size.y};
  Vector2 origin = {robot->size.x / 2.0f, robot->size.y / 2.0f};
  Vector2 direction = {cosf(robot->angle * DEG2RAD),
                       sinf(robot->angle * DEG2RAD)};
  Vector2 perpendicular = {-direction.y, direction.x};

  DrawRectanglePro(body, origin, robot->angle, robot->color);

  float frontOffset = robot->size.x * 0.38f;
  float sideOffset = robot->size.y * 0.20f;
  Vector2 frontCenter =
      Vector2Add(robot->position, Vector2Scale(direction, frontOffset));
  Vector2 leftHeadlight =
      Vector2Add(frontCenter, Vector2Scale(perpendicular, sideOffset));
  Vector2 rightHeadlight =
      Vector2Subtract(frontCenter, Vector2Scale(perpendicular, sideOffset));

  DrawCircleV(leftHeadlight, 4.0f, YELLOW);
  DrawCircleV(rightHeadlight, 4.0f, YELLOW);

  if (robot->carriedTrashIndex != -1) {
    float rearOffset = robot->size.x * 0.30f;
    Vector2 trashPosition =
        Vector2Subtract(robot->position, Vector2Scale(direction, rearOffset));

    DrawOneTrash(trashPosition);
  }
}

void HandleRobotInput(Robot *robot) {
  robot->action = ROBOT_ACTION_IDLE;

  if (IsKeyDown(KEY_RIGHT))
    robot->action = ROBOT_ACTION_ROTATE_RIGHT;
  if (IsKeyDown(KEY_LEFT))
    robot->action = ROBOT_ACTION_ROTATE_LEFT;
  if (IsKeyDown(KEY_UP))
    robot->action = ROBOT_ACTION_FORWARD;
  if (IsKeyDown(KEY_DOWN))
    robot->action = ROBOT_ACTION_BACKWARD;

  if (IsKeyDown(KEY_R))
    robot->action = ROBOT_ACTION_RECHARGE;
  else if (IsKeyPressed(KEY_SPACE))
    robot->action = ROBOT_ACTION_GRAB;
  else if (IsKeyPressed(KEY_LEFT_CONTROL))
    robot->action = ROBOT_ACTION_RELEASE;
}

void KeepRobotInsideScreen(Robot *robot, int screenWidth, int screenHeight) {
  float halfWidth = robot->size.x / 2.0f;
  float halfHeight = robot->size.y / 2.0f;

  robot->position.x =
      Clamp(robot->position.x, halfWidth, screenWidth - halfWidth);
  robot->position.y =
      Clamp(robot->position.y, halfHeight, screenHeight - halfHeight);
}

void UpdateRobotEnergy(Robot *robot, float deltaTime) {
  bool isMoving = robot->velocity != 0.0f || robot->rotation != 0.0f;

  if (robot->action == ROBOT_ACTION_RECHARGE &&
      IsRobotInsideRechargeArea(robot)) {
    robot->energy += RECHARGE_RATE * deltaTime;
  } else if (isMoving) {
    robot->energy -= MOVEMENT_ENERGY_COST * deltaTime;
  } else if (robot->action == ROBOT_ACTION_GRAB) {
    if (robot->energy >= GRAB_ENERGY_COST)
      robot->energy -= GRAB_ENERGY_COST;
  } else if (robot->action == ROBOT_ACTION_RELEASE) {
    if (robot->energy >= RELEASE_ENERGY_COST)
      robot->energy -= RELEASE_ENERGY_COST;
  } else {
    robot->energy -= IDLE_ENERGY_COST * deltaTime;
  }

  robot->energy = Clamp(robot->energy, 0.0f, robot->maxEnergy);
}
