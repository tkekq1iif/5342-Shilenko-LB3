#ifndef PLAYER_TURN_H_
#define PLAYER_TURN_H_

#include <string>

#include "ability_system.h"
#include "command.h"

class AbilityMenu;
class CommandSource;
class GameView;
class Level;
class MovementSystem;
class Robot;
class TargetSelector;

enum class PlayerAction {
	kContinue, 
	kTurnDone,
	kSave,
	kLoad,
	kMenu,
	kExit,
};

// сохранение, загрузку и выход в меню ход не выполняет, а возвращает игре
class PlayerTurn {
public:
	PlayerTurn(
		CommandSource& commands, const GameView& view, Level& level,
		MovementSystem& movement_system, AbilitySystem& ability_system,
		TargetSelector& target_selector, AbilityMenu& ability_menu);

	PlayerAction Play();
	void SetMessage(const std::string& message);

private:
	PlayerAction HandleCommand(Robot& player, const Command& command);
	bool Move(Robot& player, Direction direction);
	void ChooseAbility(Robot& player);
	void UseAbility(Robot& player, int ability_index);
	void OfferRankRewards(Robot& player);
	std::string MessageFor(AbilityResult result) const;

	CommandSource& commands_;
	const GameView& view_;
	Level& level_;
	MovementSystem& movement_system_;
	AbilitySystem& ability_system_;
	TargetSelector& target_selector_;
	AbilityMenu& ability_menu_;
	std::string message_; 
};

#endif
