#ifndef ABILITY_SYSTEM_H_
#define ABILITY_SYSTEM_H_

#include "field.h"
#include "position.h"

class Robot;

enum class AbilityResult {
	kUsed,
	kUnknownAbility,
	kBlockedByOverload,
	kNotEnoughEnergy,
	kInvalidTarget,
};

class AbilitySystem {
public:
	explicit AbilitySystem(Field& field);

	// порядок проверок: номер -> перегрузка -> энергия -> цель. энергия тратится только при успехе
	AbilityResult UseAbility(Robot& user, int ability_index, const Position& target);

private:
	Field& field_;
};

#endif
