#include "../includes/robot.h"
#include "../includes/scene.h"
#include "../includes/trash.h"
#include "../includes/reinforcement.h"

#include "raylib.h"

int main(void) {
  InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Robot");
  SetTargetFPS(60);

  Environment env = InitEnv();
  Agent agent = InitAgent();

  while (!WindowShouldClose()) {
    TrainAgent(&agent, &env);

    BeginDrawing();
    ClearBackground(GRAY);
    DrawRechargeArea();
    DrawTrashDisposalPoint();
    DrawTrash(env.trash);
    DrawRobot(&env.robot);
    DrawRobotActions(&env.robot);
    DrawRobotBattery(&env.robot);
    DrawReinforcementMode(&agent);
    EndDrawing();
  }

  CloseWindow();
  return 0;
}
