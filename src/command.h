#ifndef COMMAND_H_
#define COMMAND_H_

#include <array>

#include "position.h"

enum class CommandType {
	kMoveUp,
	kMoveDown,
	kMoveLeft,
	kMoveRight,
	kSkip,
	kAbility,
	kConfirm,
	kCancel,
	kSave,
	kLoad,
	kMenu,
	kExit, 
};

constexpr std::array<CommandType, 11> kBindableCommands = {
	CommandType::kMoveUp,
	CommandType::kMoveDown,
	CommandType::kMoveLeft,
	CommandType::kMoveRight,
	CommandType::kSkip,
	CommandType::kAbility,
	CommandType::kConfirm,
	CommandType::kCancel,
	CommandType::kSave,
	CommandType::kLoad,
	CommandType::kMenu,
};

constexpr std::array<const char*, 11> kBindableCommandNames = {
	"move_up", "move_down", "move_left", "move_right", "skip", "ability", "confirm", "cancel", "save", "load", "menu"};

class Command {
public:
	explicit Command(CommandType type);

	CommandType GetType() const;
	Direction GetDirection() const;

private:
	CommandType type_;
};

#endif
