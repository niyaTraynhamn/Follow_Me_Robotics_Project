#include <iostream>
#include <cmath>
#include <csignal>

#include <mbot_bridge/robot.h>
#include <wall_follower/common/utils.h>

bool terminate_program = false;

void handleExit(int)
{
    terminate_program = true;
}

int main(int argc, const char *argv[])
{
    signal(SIGINT, handleExit);
    signal(SIGTERM, handleExit);

    mbot_bridge::MBot mbot;

    float linear_vel = 0.5;
    float turn_angle = M_PI / 2;
    float ang_vel = M_PI / 2;
    float turn_duration = turn_angle / ang_vel;
    int square_count = 1;

    float segment_time = 1.0;
    float delta_angle = M_PI / 2;
    float current_angle = 0.0;

    for (int outer_loop = 0; outer_loop < 2; outer_loop++)
    {
        for (int side = 0; side < 4; side++)
        {
            mbot.drive(linear_vel, 0, 0);
            sleepFor(segment_time);

            mbot.stop();
            sleepFor(0.5);

            mbot.drive(0, 0, M_PI);
            sleepFor(0.5);

            mbot.stop();
            sleepFor(1);

            if (terminate_program)
            {
                break;
            }
        }
        if (terminate_program)
        {
            break;
        }
    }

    std::cout << "Stopping the robot!!" << std::endl;
    mbot.stop();
    return 0;
}
