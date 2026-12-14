#include <chrono>
#include <functional>
#include <memory>
#include <string>

#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/twist.hpp"
#include "turtlesim/msg/pose.hpp"

using namespace std::chrono_literals;

class TurtleStraight : public rclcpp::Node
{
public:
  TurtleStraight()
  : Node("straight2")
  {
    publisher_ = this->create_publisher<geometry_msgs::msg::Twist>("/turtle1/cmd_vel", 10);
    timer_ = this->create_wall_timer(100ms, std::bind(&TurtleStraight::move_forward, this));
    }
  

private:
int lap =0;
  
  void move_forward()
  {
     geometry_msgs::msg::Twist msg;
    if(lap>=115)
    {
    msg.linear.x = 0;
    msg.linear.y = 0;
    msg.angular.z = 0;
    }
    else
    {
    msg.linear.x = 1;
    msg.linear.y = 0.0;
    msg.angular.z = 0.5;
    publisher_->publish(msg);
    std::cout<<lap;
    lap++;
    }
  }

  rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr publisher_;
  rclcpp::TimerBase::SharedPtr timer_;
  rclcpp::Subscription<turtlesim::msg::Pose>::SharedPtr subscription_;
  
};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<TurtleStraight>());
  rclcpp::shutdown();
  return 0;
}