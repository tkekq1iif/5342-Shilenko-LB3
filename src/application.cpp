#include "application.h"

#include <vector>

Application::Application(CommandSource& commands, const GameView& view, const std::string& notice,
	const std::string& levels_path, const std::string& save_path)
	: commands_(commands),
	view_(view),
	ability_factory_(random_),
	status_factory_(random_),
	robot_factory_(ability_factory_),
	cell_status_placer_(random_, status_factory_),
	level_generator_(random_, robot_factory_, cell_status_placer_),
	file_levels_(levels_path, random_, robot_factory_, cell_status_placer_),
	random_levels_(level_generator_),
	endless_levels_(level_generator_),
	menu_selector_(commands, view),
	ability_menu_(menu_selector_, ability_factory_),
	save_reader_(random_, ability_factory_, status_factory_),
	save_system_(save_path, save_writer_, save_reader_),
	notice_(notice) {}

void Application::Run() {
	bool is_running = true;
	while (is_running) {
		is_running = PlayMenuChoice();
	}
}

bool Application::PlayMenuChoice() {
	const std::vector<std::string> items = {
		"Новая игра: уровни из файла",
		"Новая игра: " + std::to_string(kRandomLevelCount) + " случайных уровня",
		"Новая игра: бесконечный режим",
		"Загрузить игру",
		"Выход",
	};
	std::string title = notice_.empty() ? "Robot Arena" : notice_ + "\n\nRobot Arena";
	notice_.clear();
	GameResult result = GameResult::kToMenu;
	switch (menu_selector_.Choose(title, items, false)) {
		case 0:
			result = StartGame(GameMode::kFixed, nullptr);
			break;
		case 1:
			result = StartGame(GameMode::kRandom, nullptr);
			break;
		case 2:
			result = StartGame(GameMode::kEndless, nullptr);
			break;
		case 3:
			result = TryLoad() ? GameResult::kLoadRequested : GameResult::kToMenu;
			break;
		default: 
			return false;
	}
	while (result == GameResult::kLoadRequested) {
		result = StartGame(loaded_mode_, loaded_level_);
	}
	DescribeResult(result);
	return result != GameResult::kExit;
}

GameResult Application::StartGame(GameMode mode, const std::shared_ptr<Level>& level) {
	switch (mode) {
		case GameMode::kFixed:
			if (!file_levels_.Load(notice_)) {
				return GameResult::kToMenu;
			}
			return Play(file_levels_, level);
		case GameMode::kRandom:
			return Play(random_levels_, level);
		case GameMode::kEndless:
			return Play(endless_levels_, level);
	}
	return GameResult::kToMenu;
}

bool Application::TryLoad() {
	try {
		loaded_level_ = save_system_.Load(loaded_mode_);
	} catch (const LoadError& error) {
		notice_ = std::string("Загрузка невозможна: ") + error.what();
		return false;
	}
	return true;
}

void Application::DescribeResult(GameResult result) {
	if (result == GameResult::kWon) {
		notice_ = "Победа! Все уровни пройдены";
	} else if (result == GameResult::kLost) {
		notice_ = "Поражение: ваш робот уничтожен";
	}
}
