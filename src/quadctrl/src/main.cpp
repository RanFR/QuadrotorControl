#include "quadctrl/quadctrl.hpp"

int main(int argc, char** argv) {
  rclcpp::init(argc, argv);

  auto quadrotor_control = std::make_shared<QuadrotorControl>();
  quadrotor_control->init();

  // 在init完成后，让节点继续运行以处理回调
  rclcpp::spin(quadrotor_control);

  rclcpp::shutdown();
  return 0;
}
