cmake_minimum_required(VERSION 3.8)
project(my_bt_demo)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic -std=c++17)
endif()

# 1. 让编译器去系统里寻找我们安装好的工具箱（ROS2核心库和行为树库）
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(behaviortree_cpp REQUIRED)

# 2. 告诉编译器：把我写的 src/main.cpp 编译成一个叫 bt_demo_node 的可执行程序
add_executable(bt_demo_node src/main.cpp)

# 3. 告诉编译器：编译这个程序时，需要链接行为树库和ROS2库的头文件与依赖
ament_target_dependencies(bt_demo_node rclcpp behaviortree_cpp)

# 4. 把编译好的程序安装到系统路径，方便后续用 ros2 run 命令直接启动
install(TARGETS
  bt_demo_node
  DESTINATION lib/${PROJECT_NAME}
)

ament_package()
