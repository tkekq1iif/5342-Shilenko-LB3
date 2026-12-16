#ifndef GAME_VIEW_H_
#define GAME_VIEW_H_

#include <string>
#include <vector>

class Level;
class Position;

class GameView {
public:
	virtual ~GameView() = default;

	virtual void ShowBattle(const Level& level, const std::string& message) const = 0;
	virtual void ShowTargeting(const Level& level, const Position& cursor) const = 0;
	virtual void ShowMenu(const std::string& title, const std::vector<std::string>& items, int selected) const = 0;
};

#endif
