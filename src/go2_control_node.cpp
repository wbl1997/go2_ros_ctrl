#include <memory>
#include <string>
#include <cmath>

#include <ros/ros.h>
#include <geometry_msgs/Twist.h>

#include <unitree/robot/go2/sport/sport_client.hpp>
#include <unitree/robot/channel/channel_factory.hpp>

class Go2ControlNode
{
public:
  Go2ControlNode()
  {
    // Initialize Unitree SportClient
    // Note: Ensure the network interface is correctly configured to communicate with the robot.
    // Usually the robot IP is 192.168.123.161, and PC should be in the same subnet.
    
    // Get network interface from ROS parameter, default to "eth0"
    std::string network_interface;
    ros::NodeHandle nh_private("~");
    
    // Check if we should run in simulation/dry-run mode
    nh_private.param<bool>("dry_run", dry_run_, false);

    if (!dry_run_) {
      nh_private.param<std::string>("network_interface", network_interface, "eth0");
      
      ROS_INFO("Initializing Unitree SDK with network interface: %s", network_interface.c_str());
      unitree::robot::ChannelFactory::Instance()->Init(0, network_interface);

      sport_client_ = std::make_shared<unitree::robot::go2::SportClient>();
      sport_client_->SetTimeout(10.0f);
      sport_client_->Init();
    } else {
      ROS_INFO("Go2 Control Node running in DRY RUN mode. SDK will NOT be initialized.");
    }

    sub_ = nh_.subscribe("cmd_vel", 10, &Go2ControlNode::topic_callback, this);
    
    ROS_INFO("Go2 Control Node has been started.");
    ROS_INFO("Subscribing to cmd_vel topic.");
  }

private:
  void topic_callback(const geometry_msgs::Twist::ConstPtr& msg)
  {
    float vx = static_cast<float>(msg->linear.x);
    float vy = static_cast<float>(msg->linear.y);
    float vyaw = static_cast<float>(msg->angular.z);

    // Call Unitree SDK
    if (!dry_run_ && sport_client_) {
      // Move(vx, vy, vyaw)
      sport_client_->Move(vx, vy, vyaw);
    } else {
      ROS_INFO("[DryRun] Move command: vx=%.2f, vy=%.2f, vyaw=%.2f", vx, vy, vyaw);
    }
    // ROS_INFO("Received cmd_vel: vx=%.2f, vy=%.2f, vyaw=%.2f", vx, vy, vyaw);
  }

  ros::NodeHandle nh_;
  ros::Subscriber sub_;
  std::shared_ptr<unitree::robot::go2::SportClient> sport_client_;
  bool dry_run_;
};

int main(int argc, char * argv[])
{
  ros::init(argc, argv, "go2_control_node");
  Go2ControlNode node;
  ros::spin();
  return 0;
}
