#include "computer_turn.h"

#include "ability.h"
#include "computer_controller.h"
#include "field.h"
#include "healing.h"
#include "movement_system.h"
#include "robot.h"
#include "teleport.h"

ComputerTurn::ComputerTurn(
	Field& field, MovementSystem& movement_system, AbilitySystem& ability_system,
	ComputerController& computer_controller)
	: field_(field),
	movement_system_(movement_system),
	ability_system_(ability_system),
	computer_controller_(computer_controller) {}

void ComputerTurn::Play(Robot& robot) {
	UseHealing(robot);
	UseTeleport(robot);
	movement_system_.MakeStep(robot, computer_controller_.ChooseDirection(robot, field_));
}

void ComputerTurn::UseHealing(Robot& robot) {
	int ability_index = robot.FindAbilityIndex(Healing());
	Position position(0, 0);
	if (ability_index == Robot::kNoAbility || !field_.FindRobot(robot, position)) {
		return;
	}
	bool is_used = true;
	while (is_used && robot.GetHealth() * 2 < robot.GetMaxHealth()) { 
		is_used = ability_system_.UseAbility(robot, ability_index, position) == AbilityResult::kUsed;
	}
}

void ComputerTurn::UseTeleport(Robot& robot) {
	int ability_index = robot.FindAbilityIndex(Teleport());
	if (ability_index == Robot::kNoAbility) {
		return;
	}
	bool is_teleported = true;
	while (is_teleported) {
		is_teleported = TeleportCloserToEnemy(robot, ability_index);
	}
}

bool ComputerTurn::TeleportCloserToEnemy(Robot& robot, int ability_index) {
	Position position(0, 0);
	Position enemy_position(0, 0);
	if (!field_.FindRobot(robot, position) ||
		!computer_controller_.FindNearestEnemy(robot, position, field_, enemy_position)) {
		return false;
	}
	int best_distance = position.DistanceTo(enemy_position);
	if (best_distance <= kTeleportMinDistance) {
		return false;
	}
	const Ability& ability = *robot.GetAbilities()[ability_index];
	Position best_cell = position;
	bool is_found = false;
	for (const Position& cell : field_.GetAllPositions()) {
		if (ability.IsTargetValid(robot, cell, field_) && cell.DistanceTo(enemy_position) < best_distance) {
			best_distance = cell.DistanceTo(enemy_position); 
			best_cell = cell;
			is_found = true;
		}
	}
	return is_found && ability_system_.UseAbility(robot, ability_index, best_cell) == AbilityResult::kUsed;
}
