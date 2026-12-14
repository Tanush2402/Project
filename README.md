# ROS 2 C++ experiments

My earlier ROS 2 practice code, from basic publishers and subscribers to turtlesim, joystick control and sensor callbacks.

- [talker and listener](src) — basic topic communication.
- [fibonacci.cpp](src/fibonacci.cpp) — square Fibonacci spiral in turtlesim.
- [ps4.cpp](src/ps4.cpp) — joystick input to Twist.
- [ps4_combined.cpp](src/ps4_combined.cpp) — separate drive and arm commands.
- [gps_sub.cpp](src/gps_sub.cpp) and [lidar_min_dist.cpp](src/lidar_min_dist.cpp) — sensor experiments.

Some of these files are not included in the CMake targets yet.

## Build

In a sourced ROS 2 terminal with colcon and rosdep installed:

```bash
mkdir -p ~/robotics_examples_ws/src
cd ~/robotics_examples_ws/src
git clone https://github.com/Tanush2402/Project.git
cd ..
rosdep install --from-paths src --ignore-src -r -y
colcon build --symlink-install
source install/setup.bash
```

Run talker and listener in separate sourced terminals:

```bash
ros2 run cpp_pubsub talker
ros2 run cpp_pubsub listener
```

Keep this in a separate workspace from NOIR-26 as both packages are named cpp_pubsub. This checkout has not been rebuilt recently.

## Separate projects

- [Go to goal](https://github.com/Tanush2402/ros2-go-to-goal)
- [Motion patterns](https://github.com/Tanush2402/ros2-motion-patterns)
- [GPS waypoint navigation](https://github.com/Tanush2402/gps-waypoint-navigation)

[License](LICENSE)
