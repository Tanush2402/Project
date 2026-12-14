#include <chrono>
#include <functional>
#include <memory>
#include <iostream>
#include <string>
#include <cmath>

#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/twist.hpp"
#include "turtlesim/msg/pose.hpp"
using namespace std::chrono_literals;
class TurtleGoal : public rclcpp::Node
{
public:
  TurtleGoal()
  : Node("gtg")
  {
    publisher_ = this->create_publisher<geometry_msgs::msg::Twist>("/turtle1/cmd_vel", 10);
    subscription_ = this->create_subscription<turtlesim::msg::Pose>("/turtle1/pose", 10, std::bind(&TurtleGoal::move, this, std::placeholders::_1));
  }
private:
float x1=0,y1=0,d=0,thetaG,vel;

  void move(const turtlesim::msg::Pose::SharedPtr pos)
  {
    RCLCPP_INFO(this->get_logger(),"Turtle position -> x: %.2f, y: %.2f | theta: %.2f | linear_vel: %.2f | angular_vel: %.2f",pos->x, pos->y, pos->theta, pos->linear_velocity, pos->angular_velocity);
    float x=pos->x;
    float y=pos->y;
    float theta=pos->theta;
    
    geometry_msgs::msg::Twist msg;
    while(x1==0){
      std::cout << "Enter x coordinate: ";
      std::cin >> x1;
    }
    while(y1==0){
      std::cout << "Enter y coordinate: ";
      std::cin >> y1;
    }
     d=sqrt( ((x1-x)*(x1-x)) + ((y1-y)*(y1-y)) );

     thetaG=atan2( (y1-y) , (x1-x) );

     vel=d;

    if(d<0.001){
      msg.linear.x = 0;
      msg.angular.z = 0;
      x1=0;
      y1=0;
    }
    else{
      msg.linear.x = vel;
      msg.angular.z =4*(thetaG-theta);
    }
    publisher_->publish(msg);
  }

  rclcpp::Subscription<turtlesim::msg::Pose>::SharedPtr subscription_;
  rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr publisher_;
};
int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<TurtleGoal>());
  rclcpp::shutdown();
  return 0;
}