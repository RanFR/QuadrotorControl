cmake_minimum_required(VERSION 3.8)
project(quadctrl)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(mavros_msgs REQUIRED)

include_directories(
    include
)

# 可执行文件
add_executable(quadctrl
    src/main.cpp
    src/quadctrl.cpp
)

target_include_directories(quadctrl PRIVATE
    include
)

ament_target_dependencies(quadctrl
    rclcpp
    mavros_msgs
)

# 安装目标
install(TARGETS
  quadctrl
  DESTINATION lib/${PROJECT_NAME}
)

ament_package()
