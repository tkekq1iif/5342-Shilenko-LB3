#include "computer_controller.h"

#include "field.h"
#include "robot.h"

Direction ComputerController::ChooseDirection(const Robot& robot, const Field& field) const { 
	Position robot_position(0, 0);
	Position enemy_position(0, 0);
	if (!field.FindRobot(robot, robot_position) ||
		!FindNearestEnemy(robot, robot_position, field, enemy_position)) {
		return Direction::kNone;
	}
	Direction best_direction = Direction::kNone;
	int best_distance = robot_position.DistanceTo(enemy_position);
	for (Direction direction : kAllDirections) {
		Position next = robot_position.Shifted(direction);
		if (field.IsPassable(next) && next.DistanceTo(enemy_position) < best_distance) { // при равных расстояниях выбирается первое направление (предпочтет идти вверх)
			best_distance = next.DistanceTo(enemy_position);
			best_direction = direction;
		}
	}
	return best_direction;
}

bool ComputerController::FindNearestEnemy(
	const Robot& robot, const Position& from, const Field& field, Position& enemy_position) const {
	bool is_found = false;
	for (const Position& position : field.GetRobotPositions()) {
		if (field.GetRobotAt(position)->IsAllyOf(robot)) {
			continue;
		}
		if (!is_found || from.DistanceTo(position) < from.DistanceTo(enemy_position)) {
			enemy_position = position;
			is_found = true;
		}
	}
	return is_found;
}
