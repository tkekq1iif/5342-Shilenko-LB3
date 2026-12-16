#include "player_turn.h"

#include "ability.h"
#include "ability_menu.h"
#include "command_source.h"
#include "field.h"
#include "game_view.h"
#include "level.h"
#include "menu_selector.h"
#include "movement_system.h"
#include "robot.h"
#include "target_selector.h"

PlayerTurn::PlayerTurn(
	CommandSource& commands, const GameView& view, Level& level,
	MovementSystem& movement_system, AbilitySystem& ability_system,
	TargetSelector& target_selector, AbilityMenu& ability_menu)
	: commands_(commands),
	view_(view),
	level_(level),
	movement_system_(movement_system),
	ability_system_(ability_system),
	target_selector_(target_selector),
	ability_menu_(ability_menu) {}

PlayerAction PlayerTurn::Play() {
	Robot& player = *level_.GetPlayer();
	PlayerAction action = PlayerAction::kContinue;
	OfferRankRewards(player);
	while (action == PlayerAction::kContinue && !level_.IsWon()) {
		view_.ShowBattle(level_, message_);
		action = HandleCommand(player, commands_.ReadCommand());
	}
	return action == PlayerAction::kContinue ? PlayerAction::kTurnDone : action;
}

void PlayerTurn::SetMessage(const std::string& message) {
	message_ = message;
}

PlayerAction PlayerTurn::HandleCommand(Robot& player, const Command& command) {
	switch (command.GetType()) {
		case CommandType::kMoveUp:
		case CommandType::kMoveDown:
		case CommandType::kMoveLeft:
		case CommandType::kMoveRight:
			return Move(player, command.GetDirection()) ? PlayerAction::kTurnDone : PlayerAction::kContinue;
		case CommandType::kSkip:
			message_.clear();
			return PlayerAction::kTurnDone;
		case CommandType::kAbility:
			ChooseAbility(player);
			return PlayerAction::kContinue;
		case CommandType::kSave:
			return PlayerAction::kSave;
		case CommandType::kLoad:
			return PlayerAction::kLoad;
		case CommandType::kMenu:
			return PlayerAction::kMenu;
		case CommandType::kExit:
			return PlayerAction::kExit;
		default: 
			return PlayerAction::kContinue;
	}
}

bool PlayerTurn::Move(Robot& player, Direction direction) {
	if (!player.CanMove()) { // ход при этом не тратится, можно использовать способности или пропустить ход
		message_ = "Замедление: ходить нельзя, можно пропустить ход";
		return false;
	}
	message_.clear();
	movement_system_.MakeStep(player, direction);
	return true;
}

void PlayerTurn::ChooseAbility(Robot& player) {
	int index = ability_menu_.ChooseAbilityToUse(player);
	if (index == MenuSelector::kNoChoice) {
		message_ = player.GetAbilities().empty() ? "Способностей нет" : "";
		return;
	}
	UseAbility(player, index);
}

void PlayerTurn::UseAbility(Robot& player, int ability_index) {
	Position target(0, 0);
	level_.GetField().FindRobot(player, target); 
	if (player.GetAbilities()[ability_index]->NeedsTarget() && !target_selector_.ChooseTarget(target)) {
		message_ = "Выбор цели отменен";
		return;
	}
	message_ = MessageFor(ability_system_.UseAbility(player, ability_index, target));
	OfferRankRewards(player);
}

void PlayerTurn::OfferRankRewards(Robot& player) {
	bool is_received = true;
	while (player.GetUnspentRankRewards() > 0 && is_received) {
		is_received = ability_menu_.ChooseRankReward(player);
	}
}

std::string PlayerTurn::MessageFor(AbilityResult result) const {
	switch (result) {
		case AbilityResult::kUsed:
			return "Способность применена";
		case AbilityResult::kUnknownAbility:
			return "Способности с таким номером нет";
		case AbilityResult::kBlockedByOverload:
			return "Перегрузка: способность не сработала";
		case AbilityResult::kNotEnoughEnergy:
			return "Не хватает энергии";
		case AbilityResult::kInvalidTarget:
			return "Неподходящая цель";
	}
	return "";
}
