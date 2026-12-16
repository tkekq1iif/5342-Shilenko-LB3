#include "command.h"

Command::Command(CommandType type) : type_(type) {}

CommandType Command::GetType() const {
	return type_;
}

Direction Command::GetDirection() const {
	switch (type_) {
		case CommandType::kMoveUp:
			return Direction::kUp;
		case CommandType::kMoveDown:
			return Direction::kDown;
		case CommandType::kMoveLeft:
			return Direction::kLeft;
		case CommandType::kMoveRight:
			return Direction::kRight;
		default:
			return Direction::kNone;
	}
}
