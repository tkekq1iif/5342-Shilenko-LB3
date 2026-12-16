#ifndef FIELD_H_
#define FIELD_H_

#include <memory>
#include <vector>

#include "cell.h"
#include "position.h"

class RandomGenerator;
class Robot;
class Status;

class Field {
public:
	static constexpr int kMinSize = 5;
	static constexpr int kMaxSize = 30;

	Field(int width, int height, RandomGenerator& random);

	int GetWidth() const;
	int GetHeight() const;

	bool Contains(const Position& position) const;
	bool IsPassable(const Position& position) const;
	bool SetPassable(const Position& position, bool passable);

	Robot* GetRobotAt(const Position& position);
	const Robot* GetRobotAt(const Position& position) const;
	std::vector<Position> GetRobotPositions() const;
	std::vector<Position> GetAllPositions() const;
	bool FindRobot(const Robot& robot, Position& position) const;
	bool HasEnemyOf(const Robot& robot) const;
	std::vector<Position> FindEnemyPositions(const Robot& robot, int radius) const;

	bool PlaceRobot(Robot& robot, const Position& position);
	bool MoveRobot(const Position& from, const Position& to);
	void RemoveRobot(const Position& position);
	// единственное место, где с поля убираются погибшие роботы
	void RemoveDeadRobots();

	bool AddCellStatus(const Position& position, const std::shared_ptr<Status>& status);
	std::vector<std::shared_ptr<Status>> GetCellStatuses(const Position& position) const;

private:
	Cell& CellAt(const Position& position);
	const Cell& CellAt(const Position& position) const;
	// единственное место, где решается, кто враг: живой робот, не союзник
	bool IsEnemyAt(const Position& position, const Robot& robot) const;
	// робот получает копии всех статусов клетки, потом клетка теряет один случайный
	void ApplyCellStatuses(Cell& cell, Robot& robot);

	int width_;
	int height_;
	RandomGenerator& random_;
	std::vector<Cell> cells_;
};

#endif  
