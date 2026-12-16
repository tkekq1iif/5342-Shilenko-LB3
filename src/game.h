#ifndef GAME_H_
#define GAME_H_

#include <memory>
#include <string>

#include "ability_menu.h"
#include "battle.h"
#include "game_result.h"
#include "game_saver.h"
#include "level.h"
#include "robot.h"
#include "robot_factory.h"

class CommandSource;
class GameView;

template <typename Levels>
class Game {
public:
	// level == nullptr - новая игра, иначе продолжение загруженной
	Game(Levels& levels, const std::shared_ptr<Level>& level, CommandSource& commands, const GameView& view,
		GameSaver& saver, AbilityMenu& ability_menu, const RobotFactory& robot_factory)
		: levels_(levels),
		level_(level),
		commands_(commands),
		view_(view),
		saver_(saver),
		ability_menu_(ability_menu),
		robot_factory_(robot_factory) {}

	// message игрок увидит первым. после kLoadRequested игру можно продолжить еще одним вызовом Run
	GameResult Run(const std::string& message) {
		if (level_ == nullptr) {
			StartFirstLevel();
		}
		PlayerAction action = PlayLevel(message);
		while (action == PlayerAction::kTurnDone && level_->IsWon() && levels_.HasLevel(level_->GetNumber() + 1)) {
			StartNextLevel();
			action = PlayLevel("Уровень пройден! Начинается уровень " + std::to_string(level_->GetNumber()));
		}
		return ResultOf(action);
	}

private:
	void StartFirstLevel() {
		std::shared_ptr<Robot> player = robot_factory_.CreatePlayer();
		ability_menu_.ChooseStartAbility(*player);
		level_ = levels_.CreateLevel(1, player);
	}

	// игрок сохраняет ранг, способности, опыт и здоровье. энергия восстанавливается, статусы снимаются
	void StartNextLevel() {
		std::shared_ptr<Robot> player = level_->GetPlayer();
		player->ClearStatuses();
		player->RestoreEnergy(player->GetMaxEnergy());
		level_ = levels_.CreateLevel(level_->GetNumber() + 1, player);
	}

	PlayerAction PlayLevel(const std::string& message) {
		Battle battle(*level_, commands_, view_, ability_menu_);
		PlayerAction action = battle.Play(message);
		while (action == PlayerAction::kSave) {
			action = battle.Play(saver_.Save(levels_.GetMode(), *level_) ? "Игра сохранена" : "Не удалось сохранить игру");
		}
		return action;
	}

	GameResult ResultOf(PlayerAction action) const {
		switch (action) {
			case PlayerAction::kLoad:
				return GameResult::kLoadRequested;
			case PlayerAction::kMenu:
				return GameResult::kToMenu;
			case PlayerAction::kExit:
				return GameResult::kExit;
			default:
				return level_->IsLost() ? GameResult::kLost : GameResult::kWon;
		}
	}

	Levels& levels_;
	std::shared_ptr<Level> level_;
	CommandSource& commands_;
	const GameView& view_;
	GameSaver& saver_;
	AbilityMenu& ability_menu_;
	const RobotFactory& robot_factory_;
};

#endif
