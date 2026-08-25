#include "raylib.h"
#include "raymath.h"

#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 450

#define MOVEMENT_ENERGY_COST 2.0f
#define IDLE_ENERGY_COST 0.2f
#define GRAB_ENERGY_COST 5.0f
#define RELEASE_ENERGY_COST 3.0f
#define RECHARGE_RATE 20.0f

typedef enum {
  ROBOT_ACTION_IDLE,
  ROBOT_ACTION_GRAB,
  ROBOT_ACTION_RELEASE,
  ROBOT_ACTION_RECHARGE
} RobotAction;
typedef struct {
  Vector2 position;
  Vector2 velocity;
  Vector2 size;
  Color color;
  float speed;
  RobotAction action;

  float energy;
  float maxEnergy;
} Robot;

Robot InitRobot(void);
void UpdateRobot(Robot *robot, float deltaTime);
void DrawRobot(const Robot *robot);
void HandleRobotInput(Robot *robot);
void KeepRobotInsideScreen(Robot *robot, int screenWidth, int screenHeight);
void DrawActionButton(Rectangle bounds, const char *text, bool active);
void DrawRobotActions(const Robot *robot);
void DrawRobotBattery(const Robot *robot);
void UpdateRobotEnergy(Robot *robot, float deltaTime);

int main(void) {

  InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Robot");

  SetTargetFPS(60);

  Robot robot = InitRobot();

  while (!WindowShouldClose()) {
    float deltaTime = GetFrameTime();

    HandleRobotInput(&robot);
    UpdateRobot(&robot, deltaTime);

    BeginDrawing();
    ClearBackground(GRAY);
    DrawRobot(&robot);
    DrawRobotActions(&robot);
    DrawRobotBattery(&robot);
    EndDrawing();
  }

  CloseWindow();

  return 0;
}

Robot InitRobot(void) {
  Robot robot = {.position = {700.0f, 300.0f},
                 .velocity = {0.0f, 0.0f},
                 .size = {40.0f, 40.0f},
                 .color = BLACK,
                 .rotation = 0.0f,
                 .speed = 200.0f,
                 .energy = 50.0f,
                 .maxEnergy = 100.0f,
                 .action = ROBOT_ACTION_IDLE};

  return robot;
}

void UpdateRobot(Robot *robot, float deltaTime) {
  if (robot->action == ROBOT_ACTION_RECHARGE) {
    robot->velocity = (Vector2){0.0f, 0.0f};
  }

  if (Vector2Length(robot->velocity) > 0.0f) {
    robot->velocity =
        Vector2Scale(Vector2Normalize(robot->velocity), robot->speed);
  }

  if (robot->energy > 0.0f) {
    robot->position.x += robot->velocity.x * deltaTime;
    robot->position.y += robot->velocity.y * deltaTime;
  }

  KeepRobotInsideScreen(robot, SCREEN_WIDTH, SCREEN_HEIGHT);
  UpdateRobotEnergy(robot, deltaTime);
}

void DrawRobot(const Robot *robot) {
  DrawRectangleV(robot->position, robot->size, robot->color);
}

void HandleRobotInput(Robot *robot) {
  robot->velocity = (Vector2){0.0f, 0.0f};
  robot->action = ROBOT_ACTION_IDLE;

  if (IsKeyDown(KEY_RIGHT))
    robot->velocity.x += 1.0f;
  if (IsKeyDown(KEY_LEFT))
    robot->velocity.x -= 1.0f;
  if (IsKeyDown(KEY_UP))
    robot->velocity.y -= 1.0f;
  if (IsKeyDown(KEY_DOWN))
    robot->velocity.y += 1.0f;

  if (IsKeyDown(KEY_R))
    robot->action = ROBOT_ACTION_RECHARGE;
  else if (IsKeyPressed(KEY_SPACE))
    robot->action = ROBOT_ACTION_GRAB;
  else if (IsKeyPressed(KEY_LEFT_CONTROL))
    robot->action = ROBOT_ACTION_RELEASE;
}

void KeepRobotInsideScreen(Robot *robot, int screenWidth, int screenHeight) {
  if (robot->position.x < 0.0f)
    robot->position.x = 0.0f;

  if (robot->position.y < 0.0f)
    robot->position.y = 0.0f;

  if (robot->position.x + robot->size.x > screenWidth)
    robot->position.x = screenWidth - robot->size.x;

  if (robot->position.y + robot->size.y > screenHeight)
    robot->position.y = screenHeight - robot->size.y;
}

void DrawActionButton(Rectangle bounds, const char *text, bool active) {
  Color background = active ? GREEN : LIGHTGRAY;
  Color textColor = active ? WHITE : DARKGRAY;

  DrawRectangleRec(bounds, background);
  DrawRectangleLinesEx(bounds, 2.0f, DARKGRAY);

  int fontSize = 10;
  int textWidth = MeasureText(text, fontSize);

  int textX = (int)(bounds.x + (bounds.width - textWidth) / 2.0f);
  int textY = (int)(bounds.y + (bounds.height - fontSize) / 2.0f);

  DrawText(text, textX, textY, fontSize, textColor);
}

void DrawRobotActions(const Robot *robot) {
  float buttonSize = 40.0f;
  float gap = 5.0f;

  float centerX = buttonSize + gap * 2.0f;
  float centerY = buttonSize + gap * 2.0f;
  float spacing = buttonSize + gap;

  Rectangle up = {centerX, centerY - spacing, buttonSize, buttonSize};
  Rectangle left = {centerX - spacing, centerY, buttonSize, buttonSize};
  Rectangle down = {centerX, centerY, buttonSize, buttonSize};
  Rectangle right = {centerX + spacing, centerY, buttonSize, buttonSize};

  float actionsY = centerY + spacing;

  Rectangle grab = {centerX - spacing, actionsY, buttonSize, buttonSize};
  Rectangle release = {centerX, actionsY, buttonSize, buttonSize};
  Rectangle recharge = {centerX + spacing, actionsY, buttonSize, buttonSize};

  DrawActionButton(up, "UP", robot->velocity.y < 0.0f);
  DrawActionButton(down, "DOWN", robot->velocity.y > 0.0f);
  DrawActionButton(left, "LEFT", robot->velocity.x < 0.0f);
  DrawActionButton(right, "RIGHT", robot->velocity.x > 0.0f);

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

  float percentage = robot->energy / robot->maxEnergy;
  percentage = Clamp(percentage, 0.0f, 1.0f);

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

  DrawText(TextFormat("%.0f%%", percentage * 100.0f), (int)x + 50, (int)y + 5,
           20, BLACK);
}

void UpdateRobotEnergy(Robot *robot, float deltaTime) {
  bool isMoving = Vector2Length(robot->velocity) > 0.0f;

  if (robot->action == ROBOT_ACTION_RECHARGE) {
    robot->energy += RECHARGE_RATE * deltaTime;
  } else if (isMoving) {
    robot->energy -= MOVEMENT_ENERGY_COST * deltaTime;
  } else if (robot->action == ROBOT_ACTION_GRAB) {
    if (robot->energy >= GRAB_ENERGY_COST) {
      robot->energy -= GRAB_ENERGY_COST;
    }
  } else if (robot->action == ROBOT_ACTION_RELEASE) {
    if (robot->energy >= RELEASE_ENERGY_COST) {
      robot->energy -= RELEASE_ENERGY_COST;
    }
  } else {
    robot->energy -= IDLE_ENERGY_COST * deltaTime;
  }

  robot->energy = Clamp(robot->energy, 0.0f, robot->maxEnergy);
}
