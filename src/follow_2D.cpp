#include <iostream>
#include <cmath>
#include <vector>
#include <limits>
#include <signal.h>
#include <follow_me/common/utils.h>
#include <mbot_bridge/robot.h>

bool ctrl_c_pressed = false;
void ctrlc(int) { ctrl_c_pressed = true; }

int findMinDist(const std::vector<float> &ranges)
{
    int min_index = -1;
    float min_range = std::numeric_limits<float>::max();
    for (std::size_t i = 0; i < ranges.size(); ++i)
    {
        float r = ranges[i];
        if (r > 0.0f && r < min_range)
        {
            min_range = r;
            min_index = static_cast<int>(i);
        }
    }
    return min_index;
}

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
        int min_index = findMinDist(lidar_ranges);
        if (min_index == -1) continue;

        float nearest_distance = lidar_ranges[min_index];
        float angle_to_wall = lidar_thetas[min_index];
        float error = target_distance - nearest_distance;
        float velocity = k_p_gain * error;

        float vx = velocity * std::cos(angle_to_wall);
        float vy = velocity * std::sin(angle_to_wall);
        robot.drive(vx, vy, 0.0f);

        if (ctrl_c_pressed) break;
    }

    robot.stop();
    return 0;
}
