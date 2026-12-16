#include "field.h"

#include <algorithm>

#include "random_generator.h"
#include "robot.h"
#include "status.h"

Field::Field(int width, int height, RandomGenerator& random) 
	: width_(std::clamp(width, kMinSize, kMaxSize)),
	height_(std::clamp(height, kMinSize, kMaxSize)),
	random_(random) {
	cells_.resize(width_ * height_);
}

int Field::GetWidth() const {
	return width_;
}

int Field::GetHeight() const {
	return height_;
}

bool Field::Contains(const Position& position) const {
	return position.GetRow() >= 0 && position.GetRow() < height_ &&
		position.GetColumn() >= 0 && position.GetColumn() < width_;
}

bool Field::IsPassable(const Position& position) const {
	return Contains(position) && CellAt(position).IsPassable();
}

bool Field::SetPassable(const Position& position, bool passable) {
	return Contains(position) && CellAt(position).SetPassable(passable);
}

Robot* Field::GetRobotAt(const Position& position) {
	return Contains(position) ? CellAt(position).GetOccupant() : nullptr;
}

const Robot* Field::GetRobotAt(const Position& position) const {
	return Contains(position) ? CellAt(position).GetOccupant() : nullptr;
}

std::vector<Position> Field::GetRobotPositions() const {
	std::vector<Position> positions;
	for (int row = 0; row < height_; ++row) {
		for (int column = 0; column < width_; ++column) {
			Position position(row, column);
			if (CellAt(position).IsOccupied()) {
				positions.push_back(position);
			}
		}
	}
	return positions;
}

std::vector<Position> Field::GetAllPositions() const {
	std::vector<Position> positions;
	for (int row = 0; row < height_; ++row) {
		for (int column = 0; column < width_; ++column) {
			positions.push_back(Position(row, column));
		}
	}
	return positions;
}

bool Field::FindRobot(const Robot& robot, Position& position) const { 
	for (int row = 0; row < height_; ++row) {
		for (int column = 0; column < width_; ++column) {
			if (CellAt(Position(row, column)).GetOccupant() == &robot) {
				position = Position(row, column);
				return true;
			}
		}
	}
	return false;
}

bool Field::HasEnemyOf(const Robot& robot) const {
	for (const Position& position : GetRobotPositions()) {
		if (IsEnemyAt(position, robot)) {
			return true;
		}
	}
	return false;
}

std::vector<Position> Field::FindEnemyPositions(const Robot& robot, int radius) const {
	std::vector<Position> enemy_positions;
	Position robot_position(0, 0);
	if (!FindRobot(robot, robot_position)) {
		return enemy_positions;
	}
	for (const Position& position : GetRobotPositions()) {
		if (IsEnemyAt(position, robot) && robot_position.DistanceTo(position) <= radius) {
			enemy_positions.push_back(position);
		}
	}
	return enemy_positions;
}

bool Field::PlaceRobot(Robot& robot, const Position& position) {
	Position current_position(0, 0);
	if (!Contains(position) || FindRobot(robot, current_position)) {
		return false;
	}
	return CellAt(position).SetOccupant(robot);
}

bool Field::MoveRobot(const Position& from, const Position& to) {
	Robot* robot = GetRobotAt(from);
	if (robot == nullptr || !Contains(to) || !CellAt(to).SetOccupant(*robot)) {
		return false;
	}
	CellAt(from).ClearOccupant();
	ApplyCellStatuses(CellAt(to), *robot);
	return true;
}

void Field::RemoveRobot(const Position& position) {
	if (Contains(position)) {
		CellAt(position).ClearOccupant();
	}
}

void Field::RemoveDeadRobots() {
	for (const Position& position : GetRobotPositions()) {
		if (!GetRobotAt(position)->IsAlive()) {
			RemoveRobot(position);
		}
	}
}

bool Field::AddCellStatus(const Position& position, const std::shared_ptr<Status>& status) {
	return Contains(position) && CellAt(position).AddStatus(status);
}

std::vector<std::shared_ptr<Status>> Field::GetCellStatuses(const Position& position) const {
	if (!Contains(position)) {
		return {};
	}
	return CellAt(position).GetStatuses();
}

Cell& Field::CellAt(const Position& position) {
	return cells_[position.GetRow() * width_ + position.GetColumn()];
}

const Cell& Field::CellAt(const Position& position) const {
	return cells_[position.GetRow() * width_ + position.GetColumn()];
}

bool Field::IsEnemyAt(const Position& position, const Robot& robot) const {
	const Robot* other = GetRobotAt(position);
	return other != nullptr && other->IsAlive() && !other->IsAllyOf(robot);
}

void Field::ApplyCellStatuses(Cell& cell, Robot& robot) {
	for (const std::shared_ptr<Status>& status : cell.GetStatuses()) {
		robot.AddStatus(status->Clone()); 
	}
	if (cell.GetStatusCount() > 0) {
		cell.RemoveStatusAt(random_.NextInt(0, cell.GetStatusCount() - 1));
	}
}
