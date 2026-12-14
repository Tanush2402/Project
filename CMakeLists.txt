cmake_minimum_required(VERSION 3.12)
project(cpp_pubsub)

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)
find_package(geometry_msgs)
find_package(turtlesim)
find_package(sensor_msgs)
#find_package(example_interfaces REQUIRED)
# ... (other dependencies like rclcpp_components, rcl_interfaces, etc.)

# Example: Define executables for each demo node
add_executable(talker src/talker.cpp)
ament_target_dependencies(talker rclcpp std_msgs)

add_executable(listener src/listener.cpp)
ament_target_dependencies(listener rclcpp std_msgs)

add_executable(straight src/straight.cpp)
ament_target_dependencies(straight rclcpp geometry_msgs turtlesim)

add_executable(straight2 src/straight2.cpp)
ament_target_dependencies(straight2 rclcpp geometry_msgs turtlesim)

add_executable(square src/square.cpp)
ament_target_dependencies(square rclcpp geometry_msgs turtlesim)

add_executable(angle src/angle.cpp)
ament_target_dependencies(angle rclcpp geometry_msgs turtlesim)

add_executable(spiral src/spiral.cpp)
ament_target_dependencies(spiral rclcpp geometry_msgs turtlesim)

add_executable(square2 src/square2.cpp)
ament_target_dependencies(square2 rclcpp geometry_msgs turtlesim)

add_executable(generic src/generic.cpp)
ament_target_dependencies(generic rclcpp geometry_msgs turtlesim)

add_executable(gtg src/gtg.cpp)
ament_target_dependencies(gtg rclcpp geometry_msgs turtlesim)

add_executable(ps4 src/ps4.cpp)
ament_target_dependencies(ps4 rclcpp geometry_msgs sensor_msgs)

add_executable(fibonacci src/fibonacci.cpp)
ament_target_dependencies(fibonacci rclcpp geometry_msgs)


# (Additional executables for service nodes, parameter demo nodes, timers, etc.)

# Installation instructions
install(TARGETS
  talker
  listener
  straight
  straight2
  square
  angle
  spiral
  square2
  generic
  gtg
  ps4
  fibonacci
  # ... other executables ...
  DESTINATION lib/${PROJECT_NAME}
)

# Finally:
ament_package()