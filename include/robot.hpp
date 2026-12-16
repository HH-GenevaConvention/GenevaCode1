#pragma once

#include "main.h"

/**
 * Shared hardware map, defined in src/robot.cpp. Driver control (main.cpp)
 * and autonomous (autonomous.cpp) both use these devices.
 */

extern pros::Controller master;
extern pros::MotorGroup leftDriveTrain;
extern pros::MotorGroup rightDriveTrain;
extern pros::MotorGroup lift;

extern pros::adi::Pneumatics clawFlipper;
extern pros::adi::Pneumatics clawClipper;
