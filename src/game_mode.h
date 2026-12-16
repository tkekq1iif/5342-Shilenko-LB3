#ifndef GAME_MODE_H_
#define GAME_MODE_H_

#include <array>

enum class GameMode {
	kFixed,   
	kRandom,  
	kEndless, 
};

constexpr std::array<const char*, 3> kGameModeNames = {"fixed", "random", "endless"};

#endif
