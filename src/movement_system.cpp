#include "movement_system.h"

#include "robot.h"

MovementSystem::MovementSystem(Field& field) : field_(field) {}

void MovementSystem::MakeStep(Robot& robot, Direction direction) {
	Position position(0, 0);
	if (direction == Direction::kNone || !robot.CanMove() || !field_.FindRobot(robot, position)) {
		return;
	}
	Position target_position = position.Shifted(direction);
	if (!field_.IsPassable(target_position)) {
		return;
	}
	Robot* target = field_.GetRobotAt(target_position);
	int energy_cost = target != nullptr ? kInteractionEnergyCost : kMoveEnergyCost;
	if (!robot.TrySpendEnergy(energy_cost)) {
		return;
	}
	if (target != nullptr) {
		Interact(robot, *target);
	} else {
		field_.MoveRobot(position, target_position);
	}
}

void MovementSystem::Interact(Robot& robot, Robot& target) {
	robot.InteractWith(target);
	field_.RemoveDeadRobots();
}
