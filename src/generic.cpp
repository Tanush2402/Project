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
  : Node("generic")
  {
    publisher_ = this->create_publisher<geometry_msgs::msg::Twist>("/turtle1/cmd_vel", 10);
    timer_ = this->create_wall_timer(100ms, std::bind(&TurtleStraight::move_forward, this));
    }
  

private:
int count =0;
int step =0; 
  void move_forward()
  {
     geometry_msgs::msg::Twist msg;
    if(count>=0 && count<=19)
    {
    msg.linear.x = 1;
    msg.angular.z = 0;
    }
    if((count>=20 && count<=29))  
    {
    msg.linear.x = 0;
    msg.angular.z =(3.14*2)/6;
    }
    if(count==30)
    {
     count=0;
     step++;   
    }
    if(step>=6)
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