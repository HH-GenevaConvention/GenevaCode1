#include "robot.hpp"

#include <cstdint>
#include <vector>


namespace {

/**
 * Validated motor-port map. A negative port reverses that
 * motor so every motor in a group follows the same controller direction.
 */
const std::vector<std::int8_t> kLeftDrivePorts = {-1, -2, -11};
const std::vector<std::int8_t> kRightDrivePorts = {9, 10, 20};
const std::vector<std::int8_t> kLiftPorts = {5, -6};

/**
 * Validated ADI pneumatic-port map.
 */
constexpr std::uint8_t kClawClipperPort = 'h';
constexpr std::uint8_t kInertialPort = 16;

}

pros::Controller master(pros::E_CONTROLLER_MASTER);
pros::MotorGroup leftDriveTrain(kLeftDrivePorts);
pros::MotorGroup rightDriveTrain(kRightDrivePorts);
pros::MotorGroup lift(kLiftPorts);

pros::adi::Pneumatics clawClipper(kClawClipperPort, false, true);
pros::Imu inertialSensor(kInertialPort);