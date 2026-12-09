from launch import LaunchDescription
from launch.actions import IncludeLaunchDescription
from launch.launch_description_sources import PythonLaunchDescriptionSource
from launch.substitutions import PathJoinSubstitution
from launch_ros.actions import Node
from launch_ros.substitutions import FindPackageShare


def generate_launch_description():
    # Official MoveIt demo: move_group + RViz + ros2_control with mock hardware (no Gazebo)
    demo = IncludeLaunchDescription(
        PythonLaunchDescriptionSource(
            PathJoinSubstitution(
                [FindPackageShare("moveit_resources_panda_moveit_config"), "launch", "demo.launch.py"]
            )
        )
    )

    # Table and cube added to the planning scene
    scene = Node(
        package="panda_pick_and_place",
        executable="scene_node",
        output="screen",
    )

    return LaunchDescription([demo, scene])
