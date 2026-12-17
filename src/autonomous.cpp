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

void driveFor(int power, int ms) {
    leftDriveTrain.move(power);
    rightDriveTrain.move(power);
    pros::delay(ms);
    leftDriveTrain.move(0);
    rightDriveTrain.move(0);
}

void liftFor(int power, int ms) {
    lift.move(power);
    pros::delay(ms);
    lift.move(0);
}

void turnRight(double degrees) {
    inertialSensor.tare_rotation();
    leftDriveTrain.move(50);
    rightDriveTrain.move(-50);
    while (inertialSensor.get_rotation() < degrees) {
        pros::delay(10);
    }
    leftDriveTrain.move(0);
    rightDriveTrain.move(0);
}

void turnLeft(double degrees) {
    inertialSensor.tare_rotation();
    leftDriveTrain.move(-50);
    rightDriveTrain.move(50);
    while (inertialSensor.get_rotation() > -degrees) {
        pros::delay(10);
    }
    leftDriveTrain.move(0);
    rightDriveTrain.move(0);
}

void runAutonomous() {
    driveFor(80, 1000);
    clawClipper.retract();
    driveFor(-80, 1000);
    clawClipper.extend();
    driveFor(0, 0);
    liftFor(80, 1000);
    liftFor(-80, 1000);
    liftFor(0, 0);
    turnRight(90);
    turnLeft(90);
}
