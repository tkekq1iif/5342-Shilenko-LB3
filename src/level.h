#ifndef LEVEL_H_
#define LEVEL_H_

#include <memory>
#include <vector>

#include "field.h"

class RandomGenerator;
class Robot;

// инвариант: игрок всегда есть и до своей гибели стоит на поле
class Level {
public:
	Level(int number, int width, int height, RandomGenerator& random,
		const std::shared_ptr<Robot>& player, const Position& player_position);

	Level(const Level&) = delete;
	Level& operator=(const Level&) = delete;

	int GetNumber() const;
	Field& GetField();
	const Field& GetField() const;
	const std::shared_ptr<Robot>& GetPlayer() const;
	const std::vector<std::shared_ptr<Robot>>& GetComputerRobots() const;

	bool AddComputerRobot(const std::shared_ptr<Robot>& robot, const Position& position);

	bool IsWon() const;
	bool IsLost() const;
	// конец хода: статусы действуют, энергия восстанавливается, погибшие убираются с поля
	void EndTurn();

private:
	void EndTurnOf(Robot& robot);

	static constexpr int kEnergyRestoredPerTurn = 1;

	int number_;
	Field field_;
	std::shared_ptr<Robot> player_;
	std::vector<std::shared_ptr<Robot>> computer_robots_;
};

#endif
