#ifndef APPLICATION_H_
#define APPLICATION_H_

#include <memory>
#include <string>

#include "ability_factory.h"
#include "ability_menu.h"
#include "cell_status_placer.h"
#include "endless_levels.h"
#include "file_levels.h"
#include "game.h"
#include "game_mode.h"
#include "game_result.h"
#include "level_generator.h"
#include "load_error.h"
#include "menu_selector.h"
#include "random_generator.h"
#include "random_levels.h"
#include "robot_factory.h"
#include "save_reader.h"
#include "save_system.h"
#include "save_writer.h"
#include "status_factory.h"

class CommandSource;
class GameView;
class Level;

class Application {
public:
	Application(CommandSource& commands, const GameView& view, const std::string& notice,
		const std::string& levels_path, const std::string& save_path);

	void Run();

private:
	bool PlayMenuChoice();
	GameResult StartGame(GameMode mode, const std::shared_ptr<Level>& level);
	bool TryLoad();
	void DescribeResult(GameResult result);

	template <typename Levels>
	GameResult Play(Levels& levels, const std::shared_ptr<Level>& level) {
		Game<Levels> game(levels, level, commands_, view_, save_system_, ability_menu_, robot_factory_);
		GameResult result = game.Run("");
		while (result == GameResult::kLoadRequested && !TryLoad()) { 
			std::string message = notice_;
			notice_.clear();
			result = game.Run(message);
		}
		return result;
	}

	static constexpr int kRandomLevelCount = 3;

	CommandSource& commands_;
	const GameView& view_;
	RandomGenerator random_;
	AbilityFactory ability_factory_;
	StatusFactory status_factory_;
	RobotFactory robot_factory_;
	CellStatusPlacer cell_status_placer_;
	LevelGenerator level_generator_;
	FileLevels file_levels_;
	RandomLevels<kRandomLevelCount> random_levels_;
	EndlessLevels endless_levels_;
	MenuSelector menu_selector_;
	AbilityMenu ability_menu_;
	SaveWriter save_writer_;
	SaveReader save_reader_;
	SaveSystem save_system_;
	std::string notice_;
	GameMode loaded_mode_ = GameMode::kFixed;
	std::shared_ptr<Level> loaded_level_;
};

#endif
