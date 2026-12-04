#ifndef TRASH_H
#define TRASH_H

#include "raylib.h"
#include "robot.h"

#define TRASH_COUNT 5
#define TRASH_RADIUS 10.0f

typedef enum { TRASH_DISPOSED, TRASH_ACTIVE, TRASH_CARRIED } TrashState;

typedef struct {
  Vector2 position;
  TrashState state;
  bool active;
} Trash;

void InitTrash(Trash trash[TRASH_COUNT]);
void DrawOneTrash(Vector2 position, bool active);
void DrawTrash(const Trash trash[TRASH_COUNT]);
void UpdateRobotTrashInteraction(Robot *robot, Trash trash[TRASH_COUNT]);

void ReleaseTrash(Robot *robot, Trash trash[TRASH_COUNT]);
void CarryTrash(const Robot *robot, Trash trash[TRASH_COUNT]);
void GrabTrash(Robot *robot, Trash trash[TRASH_COUNT]);
int IsRobotInsideTrash(const Robot *robot, const Trash trash[TRASH_COUNT]);

#endif
