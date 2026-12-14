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
  : Node("circle")
  {
    publisher_ = this->create_publisher<geometry_msgs::msg::Twist>("/turtle1/cmd_vel", 10);
    timer_ = this->create_wall_timer(100ms, std::bind(&TurtleStraight::move_forward, this));

    subscription_ = this->create_subscription<turtlesim::msg::Pose>("/turtle1/pose", 10, std::bind(&TurtleStraight::turtle_cord, this, std::placeholders::_1));
    }
  

private:
int lap =0;
  void turtle_cord(const turtlesim::msg::Pose::SharedPtr msg)
  {
     RCLCPP_INFO(this->get_logger(),"Turtle position -> x: %.2f, y: %.2f | theta: %.2f | linear_vel: %.2f | angular_vel: %.2f",msg->x, msg->y, msg->theta, msg->linear_velocity, msg->angular_velocity);
    double x=msg->x;
    double y=msg->y;
    double theta=msg->theta;

    if(x>=5.0 && x<=5.4 && y>=5.6 && y<=5.8 && theta>=-2.0 && theta<=2.0)
      lap=1;
    }
  
  void move_forward()
  {
     geometry_msgs::msg::Twist msg;
    if(lap==1)
    {
    msg.linear.x = 0;
    msg.linear.y = 0;
    msg.angular.z = 0;
    }
    else
    {
    msg.linear.x = 0.5;
    msg.linear.y = 0.0;
    msg.angular.z = 0.5;
    publisher_->publish(msg);
    std::cout<<"Linear velocity: 0.5 \n";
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