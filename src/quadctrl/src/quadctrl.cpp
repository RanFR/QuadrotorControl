#include "quadctrl/quadctrl.hpp"

QuadrotorControl::QuadrotorControl() : Node("quadrotor_control") {
  RCLCPP_INFO(this->get_logger(), "Quadrotor control node created.");
}

void QuadrotorControl::state_callback(
    const mavros_msgs::msg::State::SharedPtr msg) {
  current_state_ = *msg;
  RCLCPP_DEBUG(this->get_logger(),
               "Received state update: connected=%d, armed=%d, mode=%s",
               current_state_.connected, current_state_.armed,
               current_state_.mode.c_str());
}

void QuadrotorControl::init() {
  RCLCPP_INFO(this->get_logger(), "Quadrotor control start initialization.");

  // ROS2 subscriber and service client
  state_sub_ = this->create_subscription<mavros_msgs::msg::State>(
      "/mavros/state", 10,
      std::bind(&QuadrotorControl::state_callback, this,
                std::placeholders::_1));

  arming_client_ =
      this->create_client<mavros_msgs::srv::CommandBool>("/mavros/cmd/arming");
  set_mode_client_ =
      this->create_client<mavros_msgs::srv::SetMode>("/mavros/set_mode");
  imu_freq_client_ = this->create_client<mavros_msgs::srv::MessageInterval>(
      "/mavros/set_message_interval");

  // main function
  run();
}

void QuadrotorControl::run() {
  // Wait for service clients to be available
  while (!arming_client_->wait_for_service(std::chrono::seconds(1)) &&
         !set_mode_client_->wait_for_service(std::chrono::seconds(1)) &&
         !imu_freq_client_->wait_for_service(std::chrono::seconds(1))) {
    if (!rclcpp::ok()) {
      RCLCPP_ERROR(this->get_logger(),
                   "Interrupted while waiting for services. Exiting.");
      return;
    }
    RCLCPP_INFO(this->get_logger(),
                "Waiting for MAVROS services to be available...");
  }

  // increase imu frequency
  auto imu_data_request =
      std::make_shared<mavros_msgs::srv::MessageInterval::Request>();
  auto imu_data_raw_request =
      std::make_shared<mavros_msgs::srv::MessageInterval::Request>();
  // imu/data_raw: 105, imu/data: 31
  imu_data_request->message_id = 31;
  imu_data_raw_request->message_id = 105;
  imu_data_request->message_rate = imu_data_raw_request->message_rate = 100.0;

  // Set IMU data frequency
  auto imu_data_future = imu_freq_client_->async_send_request(imu_data_request);
  if (rclcpp::spin_until_future_complete(this->get_node_base_interface(),
                                         imu_data_future) ==
          rclcpp::FutureReturnCode::SUCCESS &&
      imu_data_future.get()->success) {
    RCLCPP_INFO(this->get_logger(), "IMU data frequency set to 100Hz");
  } else {
    RCLCPP_WARN(this->get_logger(), "Failed to increase IMU data frequency");
  }

  // Set IMU data raw frequency
  auto imu_data_raw_future =
      imu_freq_client_->async_send_request(imu_data_raw_request);
  if (rclcpp::spin_until_future_complete(this->get_node_base_interface(),
                                         imu_data_raw_future) ==
          rclcpp::FutureReturnCode::SUCCESS &&
      imu_data_raw_future.get()->success) {
    RCLCPP_INFO(this->get_logger(), "IMU data raw frequency set to 100Hz");
  } else {
    RCLCPP_WARN(this->get_logger(),
                "Failed to increase IMU data raw frequency");
  }

  // check connection
  RCLCPP_INFO(this->get_logger(), "Waiting for FCU connection...");
  while (rclcpp::ok() && !current_state_.connected) {
    rclcpp::sleep_for(std::chrono::milliseconds(50));
  }

  if (current_state_.connected) {
    RCLCPP_INFO(this->get_logger(), "FCU connected.");
  }

  auto set_mode_offboard =
      std::make_shared<mavros_msgs::srv::SetMode::Request>();
  set_mode_offboard->custom_mode = "OFFBOARD";

  auto arm_cmd = std::make_shared<mavros_msgs::srv::CommandBool::Request>();
  arm_cmd->value = true;

  auto last_request = this->now();

  // offboard and arm, loop execution
  RCLCPP_INFO(this->get_logger(), "Starting offboard and arming sequence...");
  while (rclcpp::ok()) {
    if (current_state_.mode != "OFFBOARD" &&
        (this->now() - last_request > std::chrono::seconds(5))) {
      auto set_mode_future =
          set_mode_client_->async_send_request(set_mode_offboard);
      if (rclcpp::spin_until_future_complete(this->get_node_base_interface(),
                                             set_mode_future) ==
              rclcpp::FutureReturnCode::SUCCESS &&
          set_mode_future.get()->mode_sent) {
        RCLCPP_INFO(this->get_logger(), "Offboard mode enabled.");
      }
      last_request = this->now();
    } else {
      if (!current_state_.armed &&
          (this->now() - last_request > std::chrono::seconds(5))) {
        auto arm_future = arming_client_->async_send_request(arm_cmd);
        if (rclcpp::spin_until_future_complete(this->get_node_base_interface(),
                                               arm_future) ==
                rclcpp::FutureReturnCode::SUCCESS &&
            arm_future.get()->success) {
          RCLCPP_INFO(this->get_logger(), "Vehicle armed.");
          break;  // exit the loop
        }
        last_request = this->now();
      }
    }

    rclcpp::sleep_for(std::chrono::milliseconds(50));
  }

  RCLCPP_INFO(this->get_logger(), "Quadrotor control initialization complete.");
}
