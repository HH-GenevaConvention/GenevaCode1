# Drivetrain, Controls, and Testing

## Current validated port map

Do not change these values without retesting the affected mechanism.

| Mechanism | Smart or ADI ports | Notes |
| --- | --- | --- |
| Left drivetrain | `-1`, `-2`, `-11` | Three motors. A negative value reverses that motor. |
| Right drivetrain | `9`, `10`, `20` | Three motors. |
| Lift | `5`, `-6` | Two synchronized motors. A negative value reverses that motor. |
| Claw clipper pneumatic | ADI `H` | Starts retracted; its extended state is electrically low. |
| Inertial sensor | `16` | Measures how far the robot has turned. Calibrates for about 2 seconds when the program starts; keep the robot still. |

These ports are set in `src/robot.cpp`.

## Selecting the drivetrain system

In `src/main.cpp`, choose the system before building and uploading:

```cpp
constexpr DriveSystem kSelectedDriveSystem = DriveSystem::Direct;
```

Use one of these values:

| Value | Behavior |
| --- | --- |
| `DriveSystem::Direct` | Tank drive: left joystick Y controls the left motor group and right joystick Y controls the right motor group. |
| `DriveSystem::Steer` | Arcade-style steering: left joystick Y is forward/reverse throttle and right joystick X is left/right steering. |

The direct and steer systems use the same motor-port map. Change only `kSelectedDriveSystem`, rebuild, and upload to test the other behavior.

## Controller mapping

| Controller input | Direct drivetrain | Steer drivetrain |
| --- | --- | --- |
| Left joystick Y | Left drivetrain | Forward and reverse throttle |
| Right joystick Y | Right drivetrain | Not used for driving |
| Right joystick X | Not used for driving | Steering left and right |
| D-pad Up | Select normal mode | Select normal mode |
| D-pad Left | Select minimal mode | Select minimal mode |
| L1, held | Raise lift | Raise lift |
| L2, held | Lower lift | Lower lift |
| R2, pressed | Toggle claw clipper | Toggle claw clipper |

Normal mode uses full commanded motor power. Minimal mode scales drivetrain and lift commands to 50%. D-pad mode selections use a new press, so holding either button does not repeatedly switch modes. Pneumatic actions always use full output and do not scale in minimal mode.

## Steer-drive behavior

The steer system mixes throttle and steering as follows:

```text
left motor group  = throttle + steering
right motor group = throttle - steering
```

Commands are limited to the valid motor range of `-127` through `127` before minimal-mode scaling.

- With the left joystick centered, moving the right joystick rotates the robot in place.
- With the left joystick forward or backward, moving the right joystick makes the two sides run at different speeds, creating an arc.
- A small steering input creates a gentle turn; a full steering input creates the strongest turn that the motor limit allows.

## Autonomous functions

Call these inside `runAutonomous()` in `src/autonomous.cpp`. They run one at a time, in order.

| Function | What it does |
| --- | --- |
| `driveFor(power, ms)` | Runs both sides at the same power for a set time, then stops. Positive power is forward, negative is backward. |
| `liftFor(power, ms)` | Runs the lift for a set time, then stops. Positive power is up, negative is down. |
| `turnRight(degrees)` | Turns right until the inertial sensor reads that many degrees. Use a positive number. |
| `turnLeft(degrees)` | Turns left until the inertial sensor reads that many degrees. Use a positive number. |
| `clawClipper.extend()` / `clawClipper.retract()` | Moves the claw clipper piston out or in. |

Power ranges from `-127` to `127`, and time is in milliseconds (`1000` is one second). The turn functions have no time limit: if the robot is blocked or the inertial sensor is not working, a turn may not stop until autonomous ends.

## Code modules

| File | Responsibility |
| --- | --- |
| `src/robot.cpp` | Hardware map: motor, pneumatic, and sensor ports. |
| `include/robot.hpp` | Shares those devices with `main.cpp` and `autonomous.cpp`. |
| `src/main.cpp` | Controller mapping, drive-system selection, inertial sensor calibration, and PROS competition callbacks. |
| `src/autonomous.cpp` | Autonomous functions and the routine in `runAutonomous()`. |
| `include/autonomous.hpp` | Declares `runAutonomous()` for `main.cpp`. |

`main.cpp` keeps PROS's required `autonomous()` callback and forwards it to `runAutonomous()` in `src/autonomous.cpp`.

## Test checklist

1. With the robot safely elevated, select `DriveSystem::Direct`, build, upload, and verify each drivetrain side follows its joystick correctly.
2. Test normal mode, then press D-pad Left and confirm drive and lift move at half speed. Press D-pad Up to return to normal mode.
3. Hold L1 and L2 separately to verify lift direction and synchronization. Press R2 several times to verify the claw clipper extends and retracts.
4. Change only `kSelectedDriveSystem` to `DriveSystem::Steer`, then rebuild and upload.
5. With the right joystick centered, move the left joystick forward and backward to confirm straight travel.
6. With the left joystick centered, move the right joystick X left and right to confirm in-place rotation.
7. Drive slowly with the left joystick and apply progressively larger right-joystick X inputs. Confirm the turn becomes sharper as the steering input increases.
8. Before testing autonomous, confirm the inertial sensor is plugged into port `16` and keep the robot still for about 2 seconds after the program starts. Test in an open area and be ready to stop the program.
9. If a mechanism behaves unexpectedly, stop the robot before changing code. Keep the validated port map unchanged unless a focused motor or pneumatic retest identifies a wiring or direction issue.
