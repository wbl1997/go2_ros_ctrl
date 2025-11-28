cmake_minimum_required(VERSION 3.0.2)
project(go2_ros_ctrl)

add_compile_options(-std=c++14)

find_package(catkin REQUIRED COMPONENTS
  roscpp
  geometry_msgs
)

catkin_package(
#  INCLUDE_DIRS include
#  LIBRARIES go2_ros_ctrl
#  CATKIN_DEPENDS roscpp geometry_msgs
#  DEPENDS system_lib
)

# Unitree SDK2 setup
# Assuming the workspace structure is:
# /home/wbl/code/my_test/go2/
# ├── unitree_sdk2
# └── go2_ros_ws
#     └── src
#         └── go2_ros_ctrl
set(UNITREE_SDK2_PATH "${CMAKE_CURRENT_SOURCE_DIR}/../../../unitree_sdk2")
message(STATUS "Unitree SDK2 Path: ${UNITREE_SDK2_PATH}")

include_directories(${UNITREE_SDK2_PATH}/include)
include_directories(${UNITREE_SDK2_PATH}/thirdparty/include)
include_directories(${UNITREE_SDK2_PATH}/thirdparty/include/ddscxx)

if(CMAKE_HOST_SYSTEM_PROCESSOR MATCHES "x86_64")
  link_directories(${UNITREE_SDK2_PATH}/lib/x86_64)
  link_directories(${UNITREE_SDK2_PATH}/thirdparty/lib/x86_64)
elseif(CMAKE_HOST_SYSTEM_PROCESSOR MATCHES "aarch64")
  link_directories(${UNITREE_SDK2_PATH}/lib/aarch64)
  link_directories(${UNITREE_SDK2_PATH}/thirdparty/lib/aarch64)
endif()

include_directories(
  ${catkin_INCLUDE_DIRS}
)

add_executable(go2_control_node src/go2_control_node.cpp)

target_link_libraries(go2_control_node
  ${catkin_LIBRARIES}
  unitree_sdk2
  ddsc
  ddscxx
  pthread
)

# Install
install(TARGETS go2_control_node
  ARCHIVE DESTINATION ${CATKIN_PACKAGE_LIB_DESTINATION}
  LIBRARY DESTINATION ${CATKIN_PACKAGE_LIB_DESTINATION}
  RUNTIME DESTINATION ${CATKIN_PACKAGE_BIN_DESTINATION}
)

install(PROGRAMS
  scripts/keyboard_teleop.py
  DESTINATION ${CATKIN_PACKAGE_BIN_DESTINATION}
)

install(DIRECTORY launch
  DESTINATION ${CATKIN_PACKAGE_SHARE_DESTINATION}
)

if(CMAKE_HOST_SYSTEM_PROCESSOR MATCHES "x86_64")
  install(DIRECTORY ${UNITREE_SDK2_PATH}/thirdparty/lib/x86_64/
          DESTINATION ${CATKIN_PACKAGE_LIB_DESTINATION}
          FILES_MATCHING PATTERN "*.so*")
elseif(CMAKE_HOST_SYSTEM_PROCESSOR MATCHES "aarch64")
  install(DIRECTORY ${UNITREE_SDK2_PATH}/thirdparty/lib/aarch64/
          DESTINATION ${CATKIN_PACKAGE_LIB_DESTINATION}
          FILES_MATCHING PATTERN "*.so*")
endif()
