#ifndef RANDOM_LEVELS_H_
#define RANDOM_LEVELS_H_

#include <memory>

#include "game_mode.h"
#include "level_generator.h"

class Level;
class Robot;

constexpr int kUnlimitedLevels = 0;

template <int kLevelCount>
class RandomLevels {
public:
	static_assert(kLevelCount >= 0, "число уровней не может быть отрицательным");

	explicit RandomLevels(LevelGenerator& generator) : generator_(generator) {}

	GameMode GetMode() const {
		return kLevelCount == kUnlimitedLevels ? GameMode::kEndless : GameMode::kRandom;
	}

	bool HasLevel(int number) const {
		return number >= 1 && (kLevelCount == kUnlimitedLevels || number <= kLevelCount);
	}

	std::shared_ptr<Level> CreateLevel(int number, const std::shared_ptr<Robot>& player) {
		return generator_.Create(number, player);
	}

private:
	LevelGenerator& generator_;
};

#endif
