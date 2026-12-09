#include <cmath>
#include <memory>
#include <stdexcept>
#include <string>
#include <thread>
#include <vector>

#include <geometry_msgs/msg/pose.hpp>
#include <moveit/move_group_interface/move_group_interface.hpp>
#include <moveit/planning_scene_interface/planning_scene_interface.hpp>
#include <moveit_msgs/msg/attached_collision_object.hpp>
#include <rclcpp/rclcpp.hpp>
#include <tf2/LinearMath/Quaternion.hpp>
#include <tf2_geometry_msgs/tf2_geometry_msgs.hpp>

using moveit::planning_interface::MoveGroupInterface;

class PickAndPlace : public rclcpp::Node
{
public:
  PickAndPlace() : Node("pick_and_place_node", rclcpp::NodeOptions().automatically_declare_parameters_from_overrides(true))
  {
  }

  // Full pipeline: read the cube pose, pick it, place it, go back to the ready configuration
  void run()
  {
    // MoveGroupInterface needs a shared pointer to this node, not available in the constructor
    arm_ = std::make_shared<MoveGroupInterface>(shared_from_this(), "panda_arm");
    hand_ = std::make_shared<MoveGroupInterface>(shared_from_this(), "hand");
    arm_->setMaxVelocityScalingFactor(0.5);
    arm_->setMaxAccelerationScalingFactor(0.5);

    // 1. Pose of the cube (center of the box) from the planning scene
    const geometry_msgs::msg::Pose cube = getObjectPose(kCubeId);

    // 2. Ready configuration
    moveToJoints(kReadyJoints);

    // 3. Pick
    moveGripper(kGripperOpen);
    moveToPose(handPose(cube, kApproachHeight));
    moveCartesian(handPose(cube, kGraspHeight));
    attachCube();
    moveGripper(kGripperClosed);
    moveCartesian(handPose(cube, kApproachHeight));

    // 4. Place: hardcoded offset with respect to the initial cube position
    const geometry_msgs::msg::Pose place = offsetPose(cube, kPlaceOffset);
    moveToPose(handPose(place, kApproachHeight));
    moveCartesian(handPose(place, kGraspHeight));
    moveGripper(kGripperOpen);
    detachCube();
    moveCartesian(handPose(place, kApproachHeight));

    // 5. Back to the ready configuration
    moveToJoints(kReadyJoints);
    RCLCPP_INFO(get_logger(), "Pick and place completed");
  }

private:
  // Pose of a collision object in the planning scene
  geometry_msgs::msg::Pose getObjectPose(const std::string & id)
  {
    const auto poses = planning_scene_interface_.getObjectPoses({id});
    if (poses.count(id) == 0) {
      throw std::runtime_error("Object " + id + " not found in the planning scene");
    }
    const geometry_msgs::msg::Pose pose = poses.at(id);
    RCLCPP_INFO(get_logger(), "%s at [%.3f, %.3f, %.3f]", id.c_str(),
      pose.position.x, pose.position.y, pose.position.z);
    return pose;
  }

  // Attach the cube to the hand: from now on it moves with the robot and the fingers may touch it
  void attachCube()
  {
    // Attach the cube to the robot hand:
    //   1. Create an AttachedCollisionObject message.
    //   2. Specify the cube ID (kCubeId) and the attachment link ("panda_hand").
    //   3. Set the appropriate operation to attach the cube.
    //   4. Allow collisions between the cube and all links of the hand group.
    //   5. Update the planning scene using the planning scene interface.
    //   6. Log a message confirming the attachment.

    // TODO: write your code here and remove the line below
    throw std::runtime_error("attachCube() not implemented yet");
  }

  // Detach the cube: it goes back to the world at its current pose
  void detachCube()
  {
    // Detach the cube from the robot hand:
    //   1. Create an AttachedCollisionObject message.
    //   2. Specify the cube ID (kCubeId) and the attachment link ("panda_hand").
    //   3. Set the appropriate operation to detach the cube.
    //   4. Update the planning scene using the planning scene interface.
    //   5. Log a message confirming the detachment.

    // TODO: write your code here and remove the line below
    throw std::runtime_error("detachCube() not implemented yet");
  }

  // Move the fingers to the given position (distance of each finger from the center) [m]
  void moveGripper(double position)
  {
    // Move the gripper to the desired position using hand_:
    //   1. Set the target position of "panda_finger_joint1" to position
    //      (the second finger automatically mimics the first).
    //   2. Plan and execute the motion.
    //   3. Throw a std::runtime_error if the motion fails.
    //   4. Log a message reporting the gripper position.

    // TODO: write your code here and remove the two lines below
    (void)position;
    throw std::runtime_error("moveGripper() not implemented yet");
  }

  // Joint space motion
  void moveToJoints(const std::vector<double> & joints)
  {
    // Move the robot arm to the desired joint configuration using arm_:
    //   1. Set the target joint positions provided in joints.
    //   2. Plan and execute the motion.
    //   3. Throw a std::runtime_error if the motion fails.
    //   4. Log a message confirming the motion completion.

    // TODO: write your code here and remove the two lines below
    (void)joints;
    throw std::runtime_error("moveToJoints() not implemented yet");
  }

  // Motion to a pose of the end effector (panda_link8), planned in joint space
  void moveToPose(const geometry_msgs::msg::Pose & target)
  {
    // Move the robot arm to the desired end-effector pose using arm_:
    //   1. Set the target pose (position and orientation) provided in target.
    //   2. Plan and execute the motion in joint space.
    //   3. Throw a std::runtime_error if the motion fails.
    //   4. Log a message confirming the motion completion.

    // TODO: write your code here and remove the two lines below
    (void)target;
    throw std::runtime_error("moveToPose() not implemented yet");
  }

  // Straight line motion of the end effector (panda_link8) to the target pose
  void moveCartesian(const geometry_msgs::msg::Pose & target)
  {
    // Move the end effector along a straight Cartesian path using arm_:
    //   1. Create a RobotTrajectory message.
    //   2. Compute the Cartesian path to the target pose using a step size of 0.01 m.
    //   3. Throw a std::runtime_error if the complete path cannot be computed.
    //   4. Execute the computed trajectory and throw a std::runtime_error if it fails.
    //   5. Log a message confirming the motion completion.

    // TODO: write your code here and remove the two lines below
    (void)target;
    throw std::runtime_error("moveCartesian() not implemented yet");
  }

  // panda_link8 pose at the given height above the cube center, with the hand pointing down
  // (the hand is rotated by -45 degrees around z with respect to panda_link8)
  geometry_msgs::msg::Pose handPose(const geometry_msgs::msg::Pose & cube_pose, double height)
  {
    tf2::Quaternion orientation;
    orientation.setRPY(M_PI, 0.0, -M_PI / 4.0);

    geometry_msgs::msg::Pose pose;
    pose.position = cube_pose.position;
    pose.position.z += height;
    pose.orientation = tf2::toMsg(orientation);
    return pose;
  }

  geometry_msgs::msg::Pose offsetPose(
    const geometry_msgs::msg::Pose & pose, const std::vector<double> & offset)
  {
    geometry_msgs::msg::Pose result = pose;
    result.position.x += offset[0];
    result.position.y += offset[1];
    result.position.z += offset[2];
    return result;
  }

  const std::string kCubeId = "cube";
  const std::vector<double> kReadyJoints{0.0, -0.785, 0.0, -2.356, 0.0, 1.571, 0.785};  // "ready" configuration of the Panda SRDF [panda_joint1 ... panda_joint7]
  const std::vector<double> kPlaceOffset{0.0, 0.4, 0.0};  // place position w.r.t. the pick one [m]
  const double kApproachHeight = 0.25;  // panda_link8 height above the cube center before grasping [m]
  const double kGraspHeight = 0.11;     // panda_link8 height above the cube center when grasping [m]
  const double kGripperOpen = 0.035;    // finger position, open [m]
  const double kGripperClosed = 0.02;   // finger position on the 4 cm cube [m]

  std::shared_ptr<MoveGroupInterface> arm_;
  std::shared_ptr<MoveGroupInterface> hand_;
  moveit::planning_interface::PlanningSceneInterface planning_scene_interface_;
};

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);
  auto node = std::make_shared<PickAndPlace>();

  // Spin in a separate thread so that MoveIt receives the robot state while run() is blocking
  rclcpp::executors::SingleThreadedExecutor executor;
  executor.add_node(node);
  std::thread spinner([&executor]() {executor.spin();});

  try {
    node->run();
  } catch (const std::exception & e) {
    RCLCPP_ERROR(node->get_logger(), "Pick and place stopped: %s", e.what());
  }

  rclcpp::shutdown();
  spinner.join();
  return 0;
}
