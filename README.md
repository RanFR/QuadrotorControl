基于 ROS2 代码编写，用于提高 mavros 中的 IMU 发布消息频率（到 100Hz），以及四旋翼无人机切换 OFFBOARD 模式与解锁。

## 使用方法

clone 到本地。

```bash
git clone https://github.com/RanFR/Quadrotor-Control.git
```

切换到 ROS2 分支

```bash
git switch ros2
```

使用 `colcon` 编译

```bash
colcon build
```

如果需要最佳性能，请添加`Release`编译选项

```bash
colcon build --cmake-args -DCMAKE_BUILD_TYPE=Release
```

运行

```bash
ros2 run quadctrl quadctrl
```

## 待完成目标

[] 添加 launch 启动方式
