#include "autonomous.hpp"
#include "robot.hpp"

/**
 * Devices you can use here (ports are set in src/robot.cpp):
 *
 *   leftDriveTrain, rightDriveTrain   move(-127 to 127), positive = forward
 *   lift                              move(-127 to 127), positive = up
 *   clawClipper          extend(), retract(), toggle()
 *
 * Use pros::delay(ms) to wait between steps.
 */
void runAutonomous() {
    leftDriveTrain.move(80);
    rightDriveTrain.move(80);
    clawClipper.retract();
    pros::delay(1000);
    leftDriveTrain.move(-80);
    rightDriveTrain.move(-80);
    clawClipper.extend();
    pros::delay(1000);
    leftDriveTrain.move(0);
    rightDriveTrain.move(0);
}
