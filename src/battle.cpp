#include "battle.h"

#include "level.h"
#include "robot.h"

Battle::Battle(Level& level, CommandSource& commands, const GameView& view, AbilityMenu& ability_menu)
	: level_(level),
	movement_system_(level.GetField()),
	ability_system_(level.GetField()),
	computer_turn_(level.GetField(), movement_system_, ability_system_, computer_controller_),
	target_selector_(commands, view, level),
	player_turn_(commands, view, level, movement_system_, ability_system_,
		target_selector_, ability_menu) {}

PlayerAction Battle::Play(const std::string& message) {
	player_turn_.SetMessage(message);
	PlayerAction action = PlayerAction::kTurnDone;
	while (action == PlayerAction::kTurnDone && !level_.IsWon() && !level_.IsLost()) {
		action = PlayRound();
	}
	return action;
}

PlayerAction Battle::PlayRound() {
	PlayerAction action = player_turn_.Play();
	if (action != PlayerAction::kTurnDone) {
		return action;
	}
	for (const std::shared_ptr<Robot>& robot : level_.GetComputerRobots()) {
		if (robot->IsAlive()) {
			computer_turn_.Play(*robot);
		}
	}
	level_.EndTurn();
	return action;
}
