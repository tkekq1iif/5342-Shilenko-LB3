#include "file_levels.h"

#include <sstream>

#include "cell_status_placer.h"
#include "config_file.h"
#include "level.h"
#include "load_error.h"
#include "robot.h"
#include "robot_factory.h"
#include "token_reader.h"

FileLevels::FileLevels(const std::string& path, RandomGenerator& random, RobotFactory& robot_factory,
	CellStatusPlacer& cell_status_placer)
	: LevelReader(random), path_(path), robot_factory_(robot_factory), cell_status_placer_(cell_status_placer) {}

bool FileLevels::Load(std::string& error) {
	try {
		level_texts_ = ReadLevelTexts();
		for (int number = 1; number <= static_cast<int>(level_texts_.size()); ++number) {
			CreateLevel(number, robot_factory_.CreatePlayer()); 
		}
	} catch (const LoadError& load_error) {
		level_texts_.clear();
		error = "Файл уровней " + path_ + " некорректен: " + load_error.what();
		return false;
	}
	return true;
}

GameMode FileLevels::GetMode() const {
	return GameMode::kFixed;
}

bool FileLevels::HasLevel(int number) const {
	return number >= 1 && number <= static_cast<int>(level_texts_.size());
}

std::shared_ptr<Level> FileLevels::CreateLevel(int number, const std::shared_ptr<Robot>& player) {
	if (!HasLevel(number)) {
		throw LoadError("уровня " + std::to_string(number) + " нет");
	}
	std::istringstream text(level_texts_[number - 1]);
	TokenReader reader(text);
	next_player_ = player;
	status_percent_ = 0;
	std::shared_ptr<Level> level;
	try {
		level = ReadLevel(reader, number);
	} catch (const LoadError& error) {
		throw LoadError("уровень " + std::to_string(number) + ": " + error.what());
	}
	cell_status_placer_.Fill(level->GetField(), status_percent_);
	return level;
}

std::vector<std::string> FileLevels::ReadLevelTexts() const {
	std::vector<std::string> texts;
	bool is_inside_level = false;
	for (const std::string& line : ConfigFile(path_).ReadLines()) {
		std::istringstream words(line);
		std::string first_word;
		words >> first_word;
		if (first_word == "level") {
			texts.emplace_back();
			is_inside_level = true;
		} else if (!is_inside_level) {
			throw LoadError("строка \"" + line + "\" вне блока level");
		} else {
			texts.back() += line + "\n";
			is_inside_level = first_word != "end";
		}
	}
	if (texts.empty()) {
		throw LoadError("в файле нет уровней");
	}
	return texts;
}

std::shared_ptr<Robot> FileLevels::ReadPlayer(TokenReader& reader, Position& position) {
	position = reader.ReadPosition();
	return next_player_;
}

void FileLevels::ReadObject(TokenReader& reader, const std::string& kind, Level& level) {
	if (kind == "enemy" || kind == "ally") {
		ReadRobot(reader, level, kind == "enemy");
	} else if (kind == "statuses") {
		status_percent_ = reader.ReadNumber(0, kMaxPercent);
	} else {
		throw LoadError("неизвестное слово \"" + kind + "\"");
	}
}

void FileLevels::ReadRobot(TokenReader& reader, Level& level, bool is_enemy) {
	std::string name = reader.ReadWord();
	int rank = reader.ReadNumber(1, kMaxRank);
	Position position = reader.ReadPosition();
	std::shared_ptr<Robot> robot = is_enemy ? robot_factory_.CreateEnemy(name, rank) : robot_factory_.CreateAlly(name, rank);
	if (!level.AddComputerRobot(robot, position)) {
		throw LoadError("робота " + name + " нельзя поставить на клетку");
	}
}
