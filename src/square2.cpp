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
  : Node("square2")
  {
    publisher_ = this->create_publisher<geometry_msgs::msg::Twist>("/turtle1/cmd_vel", 10);
    timer_ = this->create_wall_timer(200ms, std::bind(&TurtleStraight::move_forward, this));
    }
  

private:
int count =0;
int rotate =0; 
  void move_forward()
  {
     geometry_msgs::msg::Twist msg;
    if(count>=0 && count<=19 || (count>=30 && count<=49) || (count>=60 && count<=79) || (count>=90 && count<=109))
    {
    msg.linear.x = 1;
    msg.angular.z = 0;
    }
    if((count>=20 && count<=29) ||(count>=50 && count<=59) || (count>=80 && count<=89))  
    {
    msg.linear.x = 0;
    msg.angular.z =1.57/2;
    }
    if(count>=110)
    {
    msg.linear.x = 0;
    msg.angular.z = 0;
    }
     publisher_->publish(msg);
    count++;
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