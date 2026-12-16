#include "robot.hpp"

#include <cstdint>
#include <vector>

namespace {

/**
 * Validated motor-port map. A negative port reverses that
 * motor so every motor in a group follows the same controller direction.
 */
const std::vector<std::int8_t> kLeftDrivePorts = {-2, -11, -12};
const std::vector<std::int8_t> kRightDrivePorts = {9, 20, 19};
const std::vector<std::int8_t> kLiftPorts = {1, 5, -6, -10};

/**
 * Validated ADI pneumatic-port map.
 */
constexpr std::uint8_t kClawFlipperPort = 'a';
constexpr std::uint8_t kClawClipperPort = 'b';

}

pros::Controller master(pros::E_CONTROLLER_MASTER);
pros::MotorGroup leftDriveTrain(kLeftDrivePorts);
pros::MotorGroup rightDriveTrain(kRightDrivePorts);
pros::MotorGroup lift(kLiftPorts);

pros::adi::Pneumatics clawFlipper(kClawFlipperPort, false, true);
pros::adi::Pneumatics clawClipper(kClawClipperPort, false, true);
