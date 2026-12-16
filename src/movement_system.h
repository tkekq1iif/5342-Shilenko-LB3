#ifndef MOVEMENT_SYSTEM_H_
#define MOVEMENT_SYSTEM_H_

#include "field.h"
#include "position.h"

class Robot;

class MovementSystem {
public:
	explicit MovementSystem(Field& field);

	void MakeStep(Robot& robot, Direction direction);

private:
	void Interact(Robot& robot, Robot& target);

	static constexpr int kMoveEnergyCost = 1;
	static constexpr int kInteractionEnergyCost = 2;

	Field& field_;
};

#endif
