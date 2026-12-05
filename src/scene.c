#include "../includes/scene.h"
#include "../includes/utils.h"
#include "../includes/reinforcement.h"

#include "raymath.h"

static void DrawActionButton(Rectangle bounds, const char *text, bool active) {
  Color background = active ? GREEN : LIGHTGRAY;
  Color textColor = active ? WHITE : DARKGRAY;

  DrawRectangleRec(bounds, background);
  DrawRectangleLinesEx(bounds, 2.0f, DARKGRAY);
  DrawCenteredText(text, bounds, 10, textColor);
}

void DrawRechargeArea(void) {
  Rectangle bounds = {RECHARGE_X, RECHARGE_Y, RECHARGE_WIDTH, RECHARGE_HEIGHT};

  DrawRectangleRec(bounds, SKYBLUE);
  DrawRectangleLinesEx(bounds, 3.0f, BLUE);
  DrawCenteredText("CHARGE", bounds, 16, DARKBLUE);
}

void DrawTrashDisposalPoint(void) {
  Rectangle bounds = {DISPOSAL_X, DISPOSAL_Y, DISPOSAL_WIDTH, DISPOSAL_HEIGHT};

  DrawRectangleRec(bounds, DARKGREEN);
  DrawRectangleLinesEx(bounds, 3.0f, GREEN);
  DrawCenteredText("TRASH", bounds, 16, WHITE);
}

bool IsRobotInsideRechargeArea(const Robot *robot) {
  Rectangle rechargeArea = {RECHARGE_X, RECHARGE_Y, RECHARGE_WIDTH,
                            RECHARGE_HEIGHT};
  return CheckCollisionPointRec(robot->position, rechargeArea);
}

bool IsRobotInsideDisposal(const Robot *robot) {
  Rectangle disposal = {DISPOSAL_X, DISPOSAL_Y, DISPOSAL_WIDTH,
                        DISPOSAL_HEIGHT};
  return CheckCollisionPointRec(robot->position, disposal);
}

void DrawRobotActions(const Robot *robot) {
  float buttonSize = 40.0f;
  float gap = 5.0f;
  float centerX = buttonSize + gap * 2.0f;
  float centerY = buttonSize + gap * 2.0f;
  float spacing = buttonSize + gap;
  float actionsY = centerY + spacing;

  Rectangle up = {centerX, centerY - spacing, buttonSize, buttonSize};
  Rectangle left = {centerX - spacing, centerY, buttonSize, buttonSize};
  Rectangle down = {centerX, centerY, buttonSize, buttonSize};
  Rectangle right = {centerX + spacing, centerY, buttonSize, buttonSize};
  Rectangle grab = {centerX - spacing, actionsY, buttonSize, buttonSize};
  Rectangle release = {centerX, actionsY, buttonSize, buttonSize};
  Rectangle recharge = {centerX + spacing, actionsY, buttonSize, buttonSize};

  DrawActionButton(up, "UP", robot->action == ROBOT_ACTION_FORWARD);
  DrawActionButton(down, "DOWN", robot->action == ROBOT_ACTION_BACKWARD);
  DrawActionButton(left, "LEFT", robot->action == ROBOT_ACTION_ROTATE_LEFT);
  DrawActionButton(right, "RIGHT", robot->action == ROBOT_ACTION_ROTATE_RIGHT);
  DrawActionButton(grab, "GET", robot->action == ROBOT_ACTION_GRAB);
  DrawActionButton(release, "DROP", robot->action == ROBOT_ACTION_RELEASE);
  DrawActionButton(recharge, "CHG", robot->action == ROBOT_ACTION_RECHARGE);
}

void DrawRobotBattery(const Robot *robot) {
  const float width = 150.0f;
  const float height = 30.0f;
  const float margin = 20.0f;
  const float padding = 4.0f;
  float x = SCREEN_WIDTH - width - margin;
  float y = margin;
  float percentage = Clamp(robot->energy / robot->maxEnergy, 0.0f, 1.0f);
  Color batteryColor = GREEN;

  if (percentage <= 0.25f)
    batteryColor = RED;
  else if (percentage <= 0.50f)
    batteryColor = ORANGE;

  Rectangle border = {x, y, width, height};
  Rectangle charge = {x + padding, y + padding,
                      (width - padding * 2.0f) * percentage,
                      height - padding * 2.0f};
  Rectangle terminal = {x + width, y + height * 0.25f, 6.0f, height * 0.5f};

  DrawRectangleRec(charge, batteryColor);
  DrawRectangleLinesEx(border, 2.0f, DARKGRAY);
  DrawRectangleRec(terminal, DARKGRAY);
  DrawCenteredText(TextFormat("%.0f%%", percentage * 100.0f), border, 20,
                   BLACK);
}

void DrawReinforcementMode(const Agent *agent) {
  const float batteryWidth = 150.0f;
  const float batteryHeight = 30.0f;
  const float margin = 20.0f;
  const float gap = 5.0f;
  const float barHeight = 24.0f;
  const float barWidth = (batteryWidth - gap) / 2.0f;
  float x = SCREEN_WIDTH - batteryWidth - margin;
  float y = margin + batteryHeight + gap;

  Rectangle exploit = {x, y, barWidth, barHeight};
  Rectangle explore = {x + barWidth + gap, y, barWidth, barHeight};

  DrawActionButton(exploit, "EXPLOIT", agent->mode == AGENT_EXPLOITATION);
  DrawActionButton(explore, "EXPLORE", agent->mode == AGENT_EXPLORATION);

  DrawCenteredText(TextFormat("EXPLORATION RATE: %.0f%%", agent->explorationRate*100), (Rectangle){x, y + 30, 2*barWidth, barHeight}, 15, BLACK);
  DrawCenteredText(TextFormat("EPISODE: %d", agent->episode), (Rectangle){x, y + 50, 2*barWidth, barHeight}, 15, BLACK);
}
