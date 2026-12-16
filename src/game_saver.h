#ifndef GAME_SAVER_H_
#define GAME_SAVER_H_

#include "game_mode.h"

class Level;

class GameSaver {
public:
	virtual ~GameSaver() = default;

	virtual bool Save(GameMode mode, const Level& level) = 0;
};

#endif
