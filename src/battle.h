#ifndef BATTLE_H_
#define BATTLE_H_

#include <string>

#include "ability_system.h"
#include "computer_controller.h"
#include "computer_turn.h"
#include "movement_system.h"
#include "player_turn.h"
#include "target_selector.h"

class AbilityMenu;
class CommandSource;
class GameView;
class Level;

class Battle {
public:
	Battle(Level& level, CommandSource& commands, const GameView& view, AbilityMenu& ability_menu);

	// играет, пока уровень не кончится или игрок не попросит сохранение, загрузку, меню или выход.
	PlayerAction Play(const std::string& message);

private:
	PlayerAction PlayRound();

	Level& level_;
	MovementSystem movement_system_;
	AbilitySystem ability_system_;
	ComputerController computer_controller_;
	ComputerTurn computer_turn_;
	TargetSelector target_selector_;
	PlayerTurn player_turn_;
};

#endif
