#include <chrono>
#include <functional>
#include <memory>

#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/twist.hpp"

using namespace std::chrono_literals;

// Draws a square Fibonacci spiral in turtlesim:
// drive one side, turn left 90 degrees, and make the next side
// the sum of the previous two (1, 1, 2, 3, 5, 8).
class Turtle : public rclcpp::Node
{
public:
  Turtle()
  : Node("fibonacci")
  {
    publisher_ = this->create_publisher<geometry_msgs::msg::Twist>("/turtle1/cmd_vel", 10);
    timer_ = this->create_wall_timer(100ms, std::bind(&Turtle::move, this));
  }

private:
  // The timer runs every 0.1 s, so 10 ticks = 1 s.
  // Straight: 0.5 units/s for 10 ticks per Fibonacci step.
  // Turn: pi/2 rad/s for 10 ticks = 90 degrees.
  void move()
  {
    geometry_msgs::msg::Twist msg;  // all zero = stop

    if (side_ < max_sides_) {
      if (turning_) {
        msg.angular.z = 1.5708;
      } else {
        msg.linear.x = 0.5;
      }
      ticks_++;

      int needed = turning_ ? 10 : 10 * current_;
      if (ticks_ >= needed) {
        ticks_ = 0;
        if (turning_) {
          turning_ = false;
        } else {
          RCLCPP_INFO(this->get_logger(), "Side %d done (Fibonacci %d)", side_ + 1, current_);
          int next = previous_ + current_;
          previous_ = current_;
          current_ = next;
          side_++;
          turning_ = true;
        }
      }
    }

    publisher_->publish(msg);
  }

  int previous_ = 0;
  int current_ = 1;
  int side_ = 0;
  int ticks_ = 0;
  bool turning_ = false;
  const int max_sides_ = 6;  // keeps the spiral inside the turtlesim window

  rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr publisher_;
  rclcpp::TimerBase::SharedPtr timer_;
};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<Turtle>());
  rclcpp::shutdown();
  return 0;
}
