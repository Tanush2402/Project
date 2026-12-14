#include <memory>
#include "rclcpp/rclcpp.hpp"
#include "sensor_msgs/msg/joy.hpp"
#include "geometry_msgs/msg/twist.hpp"

class JOYSTICK : public rclcpp::Node
{
public:
    JOYSTICK() 
    : Node("ps4")
    {
        publisher = this->create_publisher<geometry_msgs::msg::Twist>("cmd_vel", 10);

        subscriber = this->create_subscription<sensor_msgs::msg::Joy>(
            "joy", 10, std::bind(&JOYSTICK::joy_callback, this, std::placeholders::_1));
    }

private:
    void joy_callback(const sensor_msgs::msg::Joy::SharedPtr msg)
    {
     geometry_msgs::msg::Twist vel;

        vel.linear.x = msg->axes[1];  
        vel.angular.z = msg->axes[3];

         RCLCPP_INFO(this->get_logger(), " %.2f, %.2f", vel.linear.x, vel.angular.z);
        publisher->publish(vel);
    }

    rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr publisher;
    rclcpp::Subscription<sensor_msgs::msg::Joy>::SharedPtr subscriber;
};

int main(int argc, char *argv[])
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<JOYSTICK>());
    rclcpp::shutdown();
    return 0;
}
