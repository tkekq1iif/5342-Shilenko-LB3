#ifndef COMPUTER_TURN_H_
#define COMPUTER_TURN_H_

#include "ability_system.h"

class ComputerController;
class Field;
class MovementSystem;
class Robot;

class ComputerTurn {
public:
	ComputerTurn(
		Field& field, MovementSystem& movement_system, AbilitySystem& ability_system,
		ComputerController& computer_controller);

	void Play(Robot& robot);

private:
	void UseHealing(Robot& robot);
	void UseTeleport(Robot& robot);
	bool TeleportCloserToEnemy(Robot& robot, int ability_index);

	static constexpr int kTeleportMinDistance = 3;

	Field& field_;
	MovementSystem& movement_system_;
	AbilitySystem& ability_system_;
	ComputerController& computer_controller_;
};

#endif
