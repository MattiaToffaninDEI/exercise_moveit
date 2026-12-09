# Pick and Place with Panda and MoveIt 2

The goal of this exercise is to implement a pick-and-place application
using a Panda robot and MoveIt 2. The robot picks a cube from a table
and places it 40 cm away along the y-axis.

## Pick-and-Place Pipeline

The pick-and-place pipeline is already implemented in the `run()` method
and consists of the following steps:

1. Retrieve the cube pose from the planning scene.
2. Move the robot to the ready configuration.
3. Pick the cube:
   - Open the gripper.
   - Approach the cube from above.
   - Move down along a Cartesian path.
   - Attach the cube and close the gripper.
   - Lift the cube along a Cartesian path.
4. Place the cube:
   - Approach the target position.
   - Move down along a Cartesian path.
   - Open the gripper and detach the cube.
   - Move up along a Cartesian path.
5. Return to the ready configuration.

## Exercise

Complete the six functions marked with `TODO` in
`panda_pick_and_place/src/pick_and_place_node.cpp`:

| Function | Description |
|---|---|
| `attachCube()` | Attach the cube to the robot hand in the planning scene. |
| `detachCube()` | Detach the cube from the robot hand. |
| `moveGripper(position)` | Move the gripper fingers to a target position. |
| `moveToJoints(joints)` | Move the robot arm to a target joint configuration. |
| `moveToPose(target)` | Move the end effector to a target pose using joint-space planning. |
| `moveCartesian(target)` | Move the end effector along a straight Cartesian path. |

Each function contains a list of the steps to implement.

Do not modify the existing code outside the TODO sections.

## Build and Run

Build the workspace and source the environment:

```bash
cd ~/ros2_ws
colcon build
source install/setup.bash
```

Launch the simulation:

```bash
ros2 launch panda_pick_and_place simulation.launch.py
```

Once the robot, table and cube are visible in RViz, launch the
pick-and-place node in a second terminal:

```bash
ros2 launch panda_pick_and_place pick_and_place.launch.py
```

The node stops when an unimplemented function is called or a motion fails.
Once all functions are correctly implemented, the robot completes the
pick-and-place task and prints `Pick and place completed`.

## References

- [MoveIt 2 - Move Group Interface Tutorial](https://moveit.picknik.ai/main/doc/examples/move_group_interface/move_group_interface_tutorial.html)