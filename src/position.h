#ifndef POSITION_H_
#define POSITION_H_

#include <array>

enum class Direction {
	kNone,
	kUp,
	kDown,
	kLeft,
	kRight,
};

constexpr std::array<Direction, 4> kAllDirections = {
	Direction::kUp,
	Direction::kDown,
	Direction::kLeft,
	Direction::kRight,
};

class Position {
public:
	Position(int row, int column);

	int GetRow() const;
	int GetColumn() const;

	Position Shifted(Direction direction) const;
	int DistanceTo(const Position& other) const;

private:
	int row_;
	int column_;
};

#endif
