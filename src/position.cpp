#include "position.h"

#include <cstdlib>

Position::Position(int row, int column) : row_(row), column_(column) {}

int Position::GetRow() const {
	return row_;
}

int Position::GetColumn() const {
	return column_;
}

Position Position::Shifted(Direction direction) const {
	switch (direction) {
		case Direction::kNone:
			return *this;
		case Direction::kUp:
			return Position(row_ - 1, column_);
		case Direction::kDown:
			return Position(row_ + 1, column_);
		case Direction::kLeft:
			return Position(row_, column_ - 1);
		case Direction::kRight:
			return Position(row_, column_ + 1);
	}
	return *this; 
}

int Position::DistanceTo(const Position& other) const {
	return std::abs(row_ - other.row_) + std::abs(column_ - other.column_); 
}
