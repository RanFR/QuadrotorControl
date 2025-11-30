#ifndef QUADCTRL_QUADCTRL_HPP
#define QUADCTRL_QUADCTRL_HPP

#include <chrono>
#include <memory>

#include "mavros_msgs/msg/state.hpp"
#include "mavros_msgs/srv/command_bool.hpp"
#include "mavros_msgs/srv/message_interval.hpp"
#include "mavros_msgs/srv/set_mode.hpp"
#include "rclcpp/rclcpp.hpp"

using namespace std::chrono_literals;

class QuadrotorControl : public rclcpp::Node {
 public:
  QuadrotorControl();
  ~QuadrotorControl() = default;

  void init();
  void state_callback(const mavros_msgs::msg::State::SharedPtr msg);
  void run();

 private:
  rclcpp::Subscription<mavros_msgs::msg::State>::SharedPtr state_sub_;
  rclcpp::Client<mavros_msgs::srv::CommandBool>::SharedPtr arming_client_;
  rclcpp::Client<mavros_msgs::srv::SetMode>::SharedPtr set_mode_client_;
  rclcpp::Client<mavros_msgs::srv::MessageInterval>::SharedPtr imu_freq_client_;

  mavros_msgs::msg::State current_state_;
  rclcpp::TimerBase::SharedPtr timer_;
};

#endif
