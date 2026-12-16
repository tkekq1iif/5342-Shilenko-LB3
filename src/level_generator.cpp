#include "level_generator.h"

#include <algorithm>

#include "cell_status_placer.h"
#include "field.h"
#include "level.h"
#include "random_generator.h"
#include "robot.h"
#include "robot_factory.h"

LevelGenerator::LevelGenerator(RandomGenerator& random, RobotFactory& robot_factory, CellStatusPlacer& cell_status_placer)
	: random_(random), robot_factory_(robot_factory), cell_status_placer_(cell_status_placer) {}

std::shared_ptr<Level> LevelGenerator::Create(int number, const std::shared_ptr<Robot>& player) {
	std::shared_ptr<Level> level = std::make_shared<Level>(number, kWidth, kHeight, random_, player, Position(kHeight / 2, 0));
	PlaceWalls(level->GetField());
	PlaceEnemies(*level, number);
	// после роботов, чтобы их стартовые клетки остались без статусов
	cell_status_placer_.Fill(level->GetField(), std::min(kMaxStatusPercent, number * kStatusPercentPerLevel));
	return level;
}

void LevelGenerator::PlaceWalls(Field& field) {
	Position cell(0, 0);
	for (int attempt = 0; attempt < kWallAttempts; ++attempt) {
		if (ChooseFreeCell(field, 1, cell) && !HasWallAround(field, cell)) {
			field.SetPassable(cell, false);
		}
	}
}

void LevelGenerator::PlaceEnemies(Level& level, int number) {
	int enemy_count = std::min(kMaxEnemyCount, number + 1);
	Position cell(0, 0);
	for (int i = 0; i < enemy_count; ++i) {
		const std::string& name = enemy_names_[i % enemy_names_.size()];
		if (ChooseFreeCell(level.GetField(), kWidth / 2, cell)) { 
			level.AddComputerRobot(robot_factory_.CreateEnemy(name, number), cell);
		}
	}
}

bool LevelGenerator::HasWallAround(const Field& field, const Position& position) const {
	for (int row = position.GetRow() - 1; row <= position.GetRow() + 1; ++row) {
		for (int column = position.GetColumn() - 1; column <= position.GetColumn() + 1; ++column) {
			Position neighbour(row, column);
			if (field.Contains(neighbour) && !field.IsPassable(neighbour)) {
				return true;
			}
		}
	}
	return false;
}

bool LevelGenerator::ChooseFreeCell(const Field& field, int min_column, Position& cell) {
	std::vector<Position> free_cells;
	for (const Position& position : field.GetAllPositions()) {
		if (position.GetColumn() >= min_column && field.IsPassable(position) && field.GetRobotAt(position) == nullptr) {
			free_cells.push_back(position);
		}
	}
	if (free_cells.empty()) {
		return false;
	}
	cell = free_cells[random_.NextInt(0, static_cast<int>(free_cells.size()) - 1)];
	return true;
}
