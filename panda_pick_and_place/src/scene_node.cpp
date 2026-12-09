#include <memory>
#include <string>
#include <vector>

#include <geometry_msgs/msg/pose.hpp>
#include <moveit/planning_scene_interface/planning_scene_interface.hpp>
#include <moveit_msgs/msg/collision_object.hpp>
#include <moveit_msgs/msg/object_color.hpp>
#include <moveit_msgs/srv/apply_planning_scene.hpp>
#include <rclcpp/rclcpp.hpp>
#include <shape_msgs/msg/solid_primitive.hpp>

// Box collision object with the given size [m] and center position [m]
moveit_msgs::msg::CollisionObject makeBox(
  const std::string & id, const std::vector<double> & size, const std::vector<double> & position)
{
  moveit_msgs::msg::CollisionObject object;
  object.header.frame_id = "panda_link0";
  object.id = id;

  shape_msgs::msg::SolidPrimitive box;
  box.type = shape_msgs::msg::SolidPrimitive::BOX;
  box.dimensions = {size[0], size[1], size[2]};

  geometry_msgs::msg::Pose pose;
  pose.position.x = position[0];
  pose.position.y = position[1];
  pose.position.z = position[2];
  pose.orientation.w = 1.0;

  object.primitives.push_back(box);
  object.primitive_poses.push_back(pose);
  object.operation = moveit_msgs::msg::CollisionObject::ADD;
  return object;
}

// Add the table and the cube to the planning scene of move_group, then exit
int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);
  auto node = std::make_shared<rclcpp::Node>("scene_node");

  // Wait until move_group is ready to receive the scene
  auto client = node->create_client<moveit_msgs::srv::ApplyPlanningScene>("/apply_planning_scene");
  client->wait_for_service();

  // The cube to pick is shown in orange, the table keeps the default color of RViz
  moveit_msgs::msg::ObjectColor cube_color;
  cube_color.id = "cube";
  cube_color.color.r = 1.0;
  cube_color.color.g = 0.6;
  cube_color.color.b = 0.0;
  cube_color.color.a = 1.0;

  moveit::planning_interface::PlanningSceneInterface planning_scene_interface;
  planning_scene_interface.applyCollisionObjects(
    {
      makeBox("table", {0.4, 0.8, 0.2}, {0.5, 0.0, 0.1}),
      makeBox("cube", {0.04, 0.04, 0.08}, {0.5, -0.2, 0.24}),
    },
    {cube_color});
  RCLCPP_INFO(node->get_logger(), "Table and cube added to the planning scene");

  rclcpp::shutdown();
  return 0;
}
