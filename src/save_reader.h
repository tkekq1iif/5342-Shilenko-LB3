#ifndef SAVE_READER_H_
#define SAVE_READER_H_

#include <istream>
#include <memory>

#include "game_mode.h"
#include "level_reader.h"
#include "position.h"

class AbilityFactory;
class Level;
class RandomGenerator;
class Robot;
class StatusFactory;
class TokenReader;

class SaveReader : public LevelReader {
public:
	SaveReader(RandomGenerator& random, const AbilityFactory& ability_factory, const StatusFactory& status_factory);

	// режим игры пишется в mode только при успешном чтении
	std::shared_ptr<Level> Read(std::istream& input, GameMode& mode);

private:
	std::shared_ptr<Robot> ReadPlayer(TokenReader& reader, Position& position) override;
	void ReadObject(TokenReader& reader, const std::string& kind, Level& level) override;
	std::shared_ptr<Robot> ReadRobot(TokenReader& reader, Position& position) const;
	void ReadAbilities(TokenReader& reader, Robot& robot) const;
	void ReadStatuses(TokenReader& reader, Robot& robot) const;

	static constexpr int kMaxLevel = 100000;
	static constexpr int kMaxStat = 100000;
	static constexpr int kMaxRank = 1000;
	static constexpr int kMaxAbilityCount = 4;
	static constexpr int kMaxUpgrades = 1000;
	static constexpr int kMaxStatusCount = 4;
	static constexpr int kMaxStatusValue = 1000;

	const AbilityFactory& ability_factory_;
	const StatusFactory& status_factory_;
};

#endif
