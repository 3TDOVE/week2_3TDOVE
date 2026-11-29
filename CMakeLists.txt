cmake_minimum_required(VERSION 3.8)
project(mean_length_ros)

if(NOT CMAKE_CXX_STANDARD)
  set(CMAKE_CXX_STANDARD 17)
endif()

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(example_interfaces REQUIRED)

add_library(mean_length_lib SHARED src/mean_length.cpp)

target_include_directories(mean_length_lib PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>
)

add_executable(publisher_node src/publisher_node.cpp)
ament_target_dependencies(publisher_node rclcpp example_interfaces)

add_executable(subscriber_node src/subscriber_node.cpp)
target_link_libraries(subscriber_node mean_length_lib)
ament_target_dependencies(subscriber_node rclcpp example_interfaces)

install(TARGETS
  mean_length_lib
  publisher_node
  subscriber_node
  ARCHIVE DESTINATION lib
  LIBRARY DESTINATION lib/${PROJECT_NAME}
  RUNTIME DESTINATION lib/${PROJECT_NAME}
)

ament_export_libraries(mean_length_lib)
ament_environment_hooks("${ament_cmake_package_templates_ENVIRONMENT_HOOK_LIBRARY}")
ament_package()