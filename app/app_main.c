/**
 * @file app_main.c
 * @brief 赛题应用层入口：覆写 MSPM0_Robot_Lib 弱钩子，在此挂载自定义赛题任务。
 */
#include "Robot.h"
#include "robot_cmd.h"

static void AppMissionTask(uint32_t now_us, float dt_s)
{
    (void) now_us;
    (void) dt_s;

    /* 在此读取传感器话题并通过 RobotCmd_SetChassisCommand() 下发赛题控制目标。 */
}

bool App_Init(void)
{
    return true;
}

void App_RegisterTasks(RobotScheduler_t *sched)
{
    (void) RobotSched_Add(sched, "mission", AppMissionTask, 10000U);
}
