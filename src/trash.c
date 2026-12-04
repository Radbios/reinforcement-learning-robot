#include "../includes/trash.h"
#include "../includes/scene.h"

#include "raymath.h"

void InitTrash(Trash trash[TRASH_COUNT]) {
  Vector2 positions[TRASH_COUNT] = {{150.0f, 100.0f},
                                    {350.0f, 200.0f},
                                    {600.0f, 100.0f},
                                    {200.0f, 350.0f},
                                    {550.0f, 350.0f}};

  for (int i = 0; i < TRASH_COUNT; i++) {
    trash[i] = (Trash){.position = positions[i], .state = TRASH_ACTIVE};
  }
}

void DrawOneTrash(Vector2 position, bool active) {
  DrawCircleV(position, TRASH_RADIUS, active ? GREEN : BROWN);
  DrawCircleLines((int)position.x, (int)position.y, TRASH_RADIUS, DARKBROWN);
}

void DrawTrash(const Trash trash[TRASH_COUNT]) {
  for (int i = 0; i < TRASH_COUNT; i++) {
    if (trash[i].state != TRASH_ACTIVE)
      continue;

    DrawOneTrash(trash[i].position, trash[i].active);
  }
}  
                          
int IsRobotInsideTrash(const Robot *robot, const Trash trash[TRASH_COUNT]) {
  float robotRadius = fminf(robot->size.x, robot->size.y) / 2.0f;
  for (int i = 0; i < TRASH_COUNT; i++) {
    if (trash[i].state != TRASH_ACTIVE)
      continue;

    bool collided = CheckCollisionCircles(robot->position, robotRadius,
                                          trash[i].position, TRASH_RADIUS);

    if (collided)
      return i;
  }

  return -1;
}

void GrabTrash(Robot *robot, Trash trash[TRASH_COUNT]) {
  if (robot->carriedTrashIndex != -1)
    return;

  int idx = IsRobotInsideTrash(robot, trash);
  if (idx != -1) {
    trash[idx].state = TRASH_CARRIED;
    robot->carriedTrashIndex = idx;
  }
}

void CarryTrash(const Robot *robot, Trash trash[TRASH_COUNT]) {
  if (robot->carriedTrashIndex == -1)
    return;

  Vector2 direction = {cosf(robot->angle * DEG2RAD),
                       sinf(robot->angle * DEG2RAD)};
  float rearOffset = robot->size.x * 0.30f;

  trash[robot->carriedTrashIndex].position =
      Vector2Subtract(robot->position, Vector2Scale(direction, rearOffset));
}

void ReleaseTrash(Robot *robot, Trash trash[TRASH_COUNT]) {
  if (robot->carriedTrashIndex == -1)
    return;

  int idx = robot->carriedTrashIndex;

  if (IsRobotInsideDisposal(robot)) {
    trash[idx].state = TRASH_DISPOSED;
  } else {
    trash[idx].position = robot->position;
    trash[idx].state = TRASH_ACTIVE;
  }

  robot->carriedTrashIndex = -1;
}

void UpdateRobotTrashInteraction(Robot *robot, Trash trash[TRASH_COUNT]) {
  CarryTrash(robot, trash);

  switch (robot->action) {
  case ROBOT_ACTION_GRAB:
    GrabTrash(robot, trash);
    break;
  case ROBOT_ACTION_RELEASE:
    ReleaseTrash(robot, trash);
    break;
  default:
    break;
  }
}
