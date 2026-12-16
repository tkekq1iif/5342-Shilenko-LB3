#ifndef LEVEL_GENERATOR_H_
#define LEVEL_GENERATOR_H_

#include <memory>
#include <string>
#include <vector>

#include "position.h"

class CellStatusPlacer;
class Field;
class Level;
class RandomGenerator;
class Robot;
class RobotFactory;

// случайный уровень. чем больше номер, тем больше врагов, выше их ранг и больше клеток со статусами
class LevelGenerator {
public:
	LevelGenerator(RandomGenerator& random, RobotFactory& robot_factory, CellStatusPlacer& cell_status_placer);

	std::shared_ptr<Level> Create(int number, const std::shared_ptr<Robot>& player);

private:
	void PlaceWalls(Field& field);
	void PlaceEnemies(Level& level, int number);
	// стена не ставится рядом с другой (и по диагонали тоже), поэтому стены не могут отрезать часть поля
	bool HasWallAround(const Field& field, const Position& position) const;
	bool ChooseFreeCell(const Field& field, int min_column, Position& cell);

	static constexpr int kWidth = 12;
	static constexpr int kHeight = 8;
	static constexpr int kWallAttempts = 10;
	static constexpr int kMaxEnemyCount = 7;
	static constexpr int kStatusPercentPerLevel = 5;
	static constexpr int kMaxStatusPercent = 40;

	RandomGenerator& random_;
	RobotFactory& robot_factory_;
	CellStatusPlacer& cell_status_placer_;
	const std::vector<std::string> enemy_names_ = {"Scout", "Guard", "Tank", "Hunter", "Drone", "Brute", "Viper"};
};

#endif
