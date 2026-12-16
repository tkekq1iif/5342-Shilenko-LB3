#include "ability_system.h"

#include "ability.h"
#include "robot.h"

AbilitySystem::AbilitySystem(Field& field) : field_(field) {}

AbilityResult AbilitySystem::UseAbility(Robot& user, int ability_index, const Position& target) {
	if (ability_index < 0 || ability_index >= static_cast<int>(user.GetAbilities().size())) {
		return AbilityResult::kUnknownAbility;
	}
	if (user.TryBlockAbility()) { // перегрузка съедает попытку: способность не срабатывает, энергия цела
		return AbilityResult::kBlockedByOverload;
	}
	std::shared_ptr<Ability> ability = user.GetAbilities()[ability_index];
	if (user.GetEnergy() < ability->GetEnergyCost()) {
		return AbilityResult::kNotEnoughEnergy;
	}
	if (!ability->Use(user, target, field_)) {
		return AbilityResult::kInvalidTarget;
	}
	user.TrySpendEnergy(ability->GetEnergyCost());
	field_.RemoveDeadRobots();
	return AbilityResult::kUsed;
}
