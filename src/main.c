#include "../includes/robot.h"
#include "../includes/scene.h"
#include "../includes/trash.h"

#include "raylib.h"

int main(void) {
  InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Robot");
  SetTargetFPS(60);

  Robot robot = InitRobot();
  Trash trash[TRASH_COUNT];
  InitTrash(trash);

  while (!WindowShouldClose()) {
    float deltaTime = GetFrameTime();

    HandleRobotInput(&robot);
    UpdateRobot(&robot, deltaTime);
    UpdateRobotTrashInteraction(&robot, trash);

    BeginDrawing();
    ClearBackground(GRAY);
    DrawRechargeArea();
    DrawTrashDisposalPoint();
    DrawTrash(trash);
    DrawRobot(&robot);
    DrawRobotActions(&robot);
    DrawRobotBattery(&robot);
    DrawReinforcementMode();
    EndDrawing();
  }

  CloseWindow();
  return 0;
}
