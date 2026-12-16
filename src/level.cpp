#include "level.h"

#include <stdexcept>

#include "robot.h"

Level::Level(int number, int width, int height, RandomGenerator& random,
	const std::shared_ptr<Robot>& player, const Position& player_position)
	: number_(number), field_(width, height, random), player_(player) {
	if (player_ == nullptr || !field_.PlaceRobot(*player_, player_position)) {
		throw std::invalid_argument("игрока нельзя поставить на эту клетку");
	}
}

int Level::GetNumber() const {
	return number_;
}

Field& Level::GetField() {
	return field_;
}

const Field& Level::GetField() const {
	return field_;
}

const std::shared_ptr<Robot>& Level::GetPlayer() const {
	return player_;
}

const std::vector<std::shared_ptr<Robot>>& Level::GetComputerRobots() const {
	return computer_robots_;
}

bool Level::AddComputerRobot(const std::shared_ptr<Robot>& robot, const Position& position) {
	if (robot == nullptr || !field_.PlaceRobot(*robot, position)) {
		return false;
	}
	computer_robots_.push_back(robot);
	return true;
}

bool Level::IsWon() const {
	return player_->IsAlive() && !field_.HasEnemyOf(*player_);
}

bool Level::IsLost() const {
	return !player_->IsAlive();
}

void Level::EndTurn() {
	EndTurnOf(*player_);
	for (const std::shared_ptr<Robot>& robot : computer_robots_) {
		EndTurnOf(*robot);
	}
	field_.RemoveDeadRobots();
}

void Level::EndTurnOf(Robot& robot) {
	robot.EndTurn();
	robot.RestoreEnergy(kEnergyRestoredPerTurn);
}
