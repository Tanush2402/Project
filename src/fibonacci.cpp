#include <chrono>
#include <memory>
#include <string>
#include <functional>

#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/twist.hpp"
#include "turtlesim/msg/pose.hpp"

using namespace std::chrono_literals;

class Turtle : public rclcpp::Node
{
 public:   
 Turtle()
 : Node("demo")  
 {
   publisher_=this->create_publisher<geometry_msgs::msg::Twist>("/turtle1/cmd_vel", 10);
   timer_=this->create_wall_timer(100ms,std::bind(&Turtle::move(),this))
 } 
 private:

 void move()

 rclcpp::Publisher<geometry_msgs::msg::Twist>SharedPtr publisher_;
 rclcpp::TimerBase::SharedPtr timer_;

};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<Turtle>());
  rclcpp::shutdown();
  return 0;
}

