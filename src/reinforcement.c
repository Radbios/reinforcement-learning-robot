#include "../includes/reinforcement.h"
#include "../includes/robot.h"
#include "../includes/trash.h"

Agent InitAgent() {
  Agent agent = {0};

  return agent;
}

Environment InitEnv(void) {
  Environment env = {0};

  env.robot = InitRobot();
  InitTrash(env.trashs);

  return env;
}

void TrainAgent(Agent *agent, Environment *env) {
  float deltaTime = GetFrameTime();
  HandleRobotInput(&env->robot);
  UpdateRobot(&env->robot, deltaTime);
  UpdateRobotTrashInteraction(&env->robot, env->trashs);
}
