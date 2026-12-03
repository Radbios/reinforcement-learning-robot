#ifndef SCENE_H
#define SCENE_H

#include "robot.h"

typedef struct Agent Agent;

#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 450

#define DISPOSAL_X 20.0f
#define DISPOSAL_Y 350.0f
#define DISPOSAL_WIDTH 80.0f
#define DISPOSAL_HEIGHT 80.0f

#define RECHARGE_X 680.0f
#define RECHARGE_Y 350.0f
#define RECHARGE_WIDTH 100.0f
#define RECHARGE_HEIGHT 80.0f

void DrawRechargeArea(void);
void DrawTrashDisposalPoint(void);
void DrawRobotActions(const Robot *robot);
void DrawRobotBattery(const Robot *robot);
void DrawReinforcementMode(const Agent *agent);

bool IsRobotInsideRechargeArea(const Robot *robot);
bool IsRobotInsideDisposal(const Robot *robot);

#endif
