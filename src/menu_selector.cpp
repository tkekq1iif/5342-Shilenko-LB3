#include "menu_selector.h"

#include "command_source.h"
#include "game_view.h"

MenuSelector::MenuSelector(CommandSource& commands, const GameView& view) : commands_(commands), view_(view) {}

int MenuSelector::Choose(const std::string& title, const std::vector<std::string>& items, bool can_cancel) {
	int item_count = static_cast<int>(items.size());
	int selected = 0;
	int choice = kNoChoice;
	bool is_finished = items.empty();
	while (!is_finished) {
		view_.ShowMenu(title, items, selected);
		switch (commands_.ReadCommand().GetType()) {
			case CommandType::kMoveUp:
				selected = (selected + item_count - 1) % item_count;
				break;
			case CommandType::kMoveDown:
				selected = (selected + 1) % item_count;
				break;
			case CommandType::kConfirm:
				choice = selected;
				is_finished = true;
				break;
			case CommandType::kCancel:
				is_finished = can_cancel;
				break;
			case CommandType::kExit:
				is_finished = true;
				break;
			default:
				break;
		}
	}
	return choice;
}
