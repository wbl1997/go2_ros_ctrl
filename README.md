# Unitree Go2 ROS 1 Control Package

这是一个用于通过 ROS 1 控制 Unitree Go2 机器狗的功能包。它基于 `unitree_sdk2` 开发，提供了通过 `cmd_vel` 话题控制机器狗移动的接口。

## 目录结构说明

为了确保编译通过，请务必遵循以下目录结构：

```
~/your_workspace/          <-- 项目根目录
├── unitree_sdk2/          <-- Unitree SDK2 仓库
└── go2_ros_ws/            <-- ROS 工作空间
    ├── src/
    │   └── go2_ros_ctrl/  <-- 本 ROS 包
    ├── build/
    └── devel/
```

## 1. 环境准备

*   **操作系统**: Ubuntu 20.04 (推荐)
*   **ROS 版本**: Noetic
*   **编译工具**: `catkin_tools` (推荐) 或 `catkin_make`

安装基础依赖：
```bash
sudo apt update
sudo apt install git python3-catkin-tools ros-noetic-geometry-msgs ros-noetic-roscpp
```

## 2. 下载与构建

### 2.1 创建项目目录

```bash
mkdir -p ~/go2_project/go2_ros_ws/src
cd ~/go2_project
```

### 2.2 下载 Unitree SDK2

将 SDK 下载到 ROS 工作空间的**同级目录**：

```bash
git clone https://github.com/unitreerobotics/unitree_sdk2.git
```

### 2.3 下载本 ROS 包

```bash
cd ~/go2_project/go2_ros_ws/src
git clone https://github.com/wbl1997/go2_ros_ctrl.git
```

### 2.4 编译 ROS 包

```bash
cd ~/go2_project/go2_ros_ws
catkin build go2_ros_ctrl
# 或者使用 catkin_make
# catkin_make
```

如果编译报错提示找不到 `unitree_sdk2`，请检查目录结构是否符合上述说明。

## 3. 运行与测试

### 3.1 仿真测试 (Dry Run)

在不连接真实机器狗的情况下，可以使用 `dry_run` 模式测试 ROS 节点逻辑和键盘控制。

**方法一：使用一键测试脚本**

```bash
cd ~/go2_project/go2_ros_ws
./src/go2_ros_ctrl/launch/test_dry_run.sh
```
此脚本会自动打开多个终端，分别运行 `roscore`、控制节点和键盘控制。

**方法二：手动运行**

1.  启动控制节点（Dry Run 模式）：
    ```bash
    source devel/setup.bash
    roslaunch go2_ros_ctrl go2_ctrl.launch dry_run:=true
    ```

2.  新开终端，启动键盘控制：
    ```bash
    source devel/setup.bash
    rosrun go2_ros_ctrl keyboard_teleop.py
    ```

### 3.2 实机控制

**警告：请确保机器狗有足够的活动空间，并已吊起或处于安全状态。**

1.  **连接网络**：
    *   使用网线连接电脑和机器狗。
    *   机器狗默认 IP 通常为 `192.168.123.161`。
    *   将电脑的有线网卡 IP 设置为 `192.168.123.x` (例如 `192.168.123.10`)。

2.  **确认网络接口**：
    使用 `ifconfig` 或 `ip addr` 查看连接机器狗的网卡名称（例如 `eth0`, `enp3s0` 等）。

3.  **启动控制节点**：
    ```bash
    source devel/setup.bash
    # 将 eth0 替换为您的实际网卡名称
    roslaunch go2_ros_ctrl go2_ctrl.launch network_interface:=eth0
    ```

4.  **发送指令**：
    您可以使用键盘控制节点，或者直接发布话题：
    ```bash
    rostopic pub /cmd_vel geometry_msgs/Twist "linear:
      x: 0.3
      y: 0.0
      z: 0.0
    angular:
      x: 0.0
      y: 0.0
      z: 0.0" -r 10
    ```

## 4. 常见问题

*   **编译错误：找不到头文件**
    *   检查 `unitree_sdk2` 是否在 `go2_ros_ws` 的同级目录下。
    *   检查 `CMakeLists.txt` 中的 `UNITREE_SDK2_PATH` 设置。

*   **运行错误：段错误 (Segmentation fault)**
    *   如果在非 Dry Run 模式下运行，请确保已正确指定 `network_interface`，并且该网卡已启用。
    *   SDK 初始化需要有效的网络接口。

*   **无法控制机器狗**
    *   检查电脑 IP 是否在 `192.168.123.x` 网段。
    *   尝试 ping 机器狗：`ping 192.168.123.161`。
    *   确保机器狗处于站立状态且未进入其他独占模式。
