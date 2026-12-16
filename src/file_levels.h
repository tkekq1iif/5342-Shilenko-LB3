#ifndef FILE_LEVELS_H_
#define FILE_LEVELS_H_

#include <memory>
#include <string>
#include <vector>

#include "game_mode.h"
#include "level_reader.h"

class CellStatusPlacer;
class Level;
class RandomGenerator;
class Robot;
class RobotFactory;
class TokenReader;

// wall <строка> <столбец>, enemy|ally <имя> <ранг> <строка> <столбец>, statuses <процент клеток со статусами>
class FileLevels : public LevelReader {
public:
	FileLevels(const std::string& path, RandomGenerator& random, RobotFactory& robot_factory,
		CellStatusPlacer& cell_status_placer);

	bool Load(std::string& error);

	GameMode GetMode() const;
	bool HasLevel(int number) const;
	std::shared_ptr<Level> CreateLevel(int number, const std::shared_ptr<Robot>& player);

private:
	std::vector<std::string> ReadLevelTexts() const;
	std::shared_ptr<Robot> ReadPlayer(TokenReader& reader, Position& position) override;
	void ReadObject(TokenReader& reader, const std::string& kind, Level& level) override;
	void ReadRobot(TokenReader& reader, Level& level, bool is_enemy);

	static constexpr int kMaxRank = 50;
	static constexpr int kMaxPercent = 100;

	std::string path_;
	RobotFactory& robot_factory_;
	CellStatusPlacer& cell_status_placer_;
	std::vector<std::string> level_texts_;
	std::shared_ptr<Robot> next_player_; 
	int status_percent_ = 0;
};

#endif
