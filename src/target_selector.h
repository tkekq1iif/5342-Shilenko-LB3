#ifndef TARGET_SELECTOR_H_
#define TARGET_SELECTOR_H_

#include "position.h"

class CommandSource;
class GameView;
class Level;

class TargetSelector {
public:
	TargetSelector(CommandSource& commands, const GameView& view, const Level& level);

	bool ChooseTarget(Position& target);

private:
	CommandSource& commands_;
	const GameView& view_;
	const Level& level_;
};

#endif
