wspath="/home/wbl/code/my_test/go2/go2_ros_ws/"

gnome-terminal -x bash -c "roscore" & sleep 3

gnome-terminal -x bash -c "
source $wspath/devel/setup.bash
roslaunch go2_ros_ctrl go2_ctrl.launch
" & sleep 2

gnome-terminal -x bash -c "
source $wspath/devel/setup.bash
rosrun go2_ros_ctrl keyboard_teleop.py
"