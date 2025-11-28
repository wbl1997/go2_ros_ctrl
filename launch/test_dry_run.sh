#!/bin/bash
wspath="/home/wbl/code/my_test/go2/go2_ros_ws/"

# Start roscore
gnome-terminal --title="roscore" -- bash -c "roscore; exec bash" & 
sleep 3

# Start go2_control_node in dry_run mode
gnome-terminal --title="go2_control_node" -- bash -c "
source $wspath/devel/setup.bash
roslaunch go2_ros_ctrl go2_ctrl.launch dry_run:=true
exec bash
" & 
sleep 2

# Start keyboard teleop
gnome-terminal --title="keyboard_teleop" -- bash -c "
source $wspath/devel/setup.bash
rosrun go2_ros_ctrl keyboard_teleop.py
exec bash
"
