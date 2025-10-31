#include <iostream>
#include <cmath>
#include <vector>
#include <signal.h>
#include <follow_me/common/utils.h>
#include <mbot_bridge/robot.h>

bool ctrl_c_pressed = false;
void ctrlc(int) { ctrl_c_pressed = true; }

int main(int argc, const char *argv[])
{
    signal(SIGINT, ctrlc);
    signal(SIGTERM, ctrlc);

    mbot_bridge::MBot robot;
    std::vector<float> lidar_ranges;
    std::vector<float> lidar_thetas;

    float target_distance = 0.5f;
    float k_p_gain = 1.0f;

    while (true)
    {
        robot.readLidarScan(lidar_ranges, lidar_thetas);
        float front_distance = findFwdDist(lidar_ranges, lidar_thetas);
        if (front_distance < 0) continue;

        float error = target_distance - front_distance;
        float linear_velocity = k_p_gain * error;
        robot.drive(linear_velocity, 0.0f, 0.0f);

        if (ctrl_c_pressed) break;
    }

    robot.stop();
    return 0;
}
