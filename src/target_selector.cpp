#include "target_selector.h"

#include "command_source.h"
#include "game_view.h"
#include "level.h"

TargetSelector::TargetSelector(CommandSource& commands, const GameView& view, const Level& level)
	: commands_(commands), view_(view), level_(level) {}

bool TargetSelector::ChooseTarget(Position& target) {
	Position cursor = target;
	bool is_finished = false;
	bool is_chosen = false;
	while (!is_finished) {
		view_.ShowTargeting(level_, cursor);
		Command command = commands_.ReadCommand();
		Position next = cursor.Shifted(command.GetDirection());
		if (level_.GetField().Contains(next)) {
			cursor = next;
		}
		is_chosen = command.GetType() == CommandType::kConfirm;
		is_finished = is_chosen || command.GetType() == CommandType::kCancel || command.GetType() == CommandType::kExit;
	}
	if (is_chosen) {
		target = cursor;
	}
	return is_chosen;
}
