#ifndef SCENE_H
#define SCENE_H

#include "robot.h"

#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 450

void DrawRechargeArea(void);
void DrawTrashDisposalPoint(void);
void DrawRobotActions(const Robot *robot);
void DrawRobotBattery(const Robot *robot);
void DrawReinforcementMode(void);

bool IsRobotInsideRechargeArea(const Robot *robot);
bool IsRobotInsideDisposal(const Robot *robot);

#endif
