#ifndef COMPUTER_CONTROLLER_H_
#define COMPUTER_CONTROLLER_H_

#include "position.h"

class Field;
class Robot;

class ComputerController {
public:
	Direction ChooseDirection(const Robot& robot, const Field& field) const;
	bool FindNearestEnemy(
		const Robot& robot, const Position& from, const Field& field, Position& enemy_position) const;
};

#endif
