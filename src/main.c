#include "../includes/reinforcement.h"
#include "../includes/robot.h"
#include "../includes/scene.h"
#include "../includes/trash.h"

#include "raylib.h"
#include <stdio.h>
#include <time.h>

int main(void) {
  InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Robot");
  SetRandomSeed(time(NULL));
  SetTargetFPS(60);

  static Agent agent;

  Environment env = InitEnv();

  if (!ImportTrain(&agent, "train.agent")) {
    InitAgent(&agent);
  }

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

  if (!ExportTrain(&agent, "train.agent")) {
    printf("[ERROR] Train Export\n");
  }

  CloseWindow();
  return 0;
}
