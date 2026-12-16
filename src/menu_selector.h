#ifndef MENU_SELECTOR_H_
#define MENU_SELECTOR_H_

#include <string>
#include <vector>

class CommandSource;
class GameView;

class MenuSelector {
public:
	static constexpr int kNoChoice = -1;

	MenuSelector(CommandSource& commands, const GameView& view);

	int Choose(const std::string& title, const std::vector<std::string>& items, bool can_cancel);

private:
	CommandSource& commands_;
	const GameView& view_;
};

#endif
