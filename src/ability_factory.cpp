#include "ability_factory.h"

#include "around_strike.h"
#include "far_strike.h"
#include "healing.h"
#include "random_generator.h"
#include "teleport.h"

AbilityFactory::AbilityFactory(RandomGenerator& random) : random_(random) {}

std::vector<std::shared_ptr<Ability>> AbilityFactory::CreateAllAbilities() const {
	return {
		std::make_shared<AroundStrike>(),
		std::make_shared<FarStrike>(),
		std::make_shared<Healing>(),
		std::make_shared<Teleport>(),
	};
}

std::shared_ptr<Ability> AbilityFactory::CreateRandomEnemyAbility() {
	if (random_.NextInt(0, 1) == 0) {
		return std::make_shared<Healing>();
	}
	return std::make_shared<Teleport>();
}

std::shared_ptr<Ability> AbilityFactory::CreateByTypeName(const std::string& type_name) const {
	for (const std::shared_ptr<Ability>& ability : CreateAllAbilities()) {
		if (ability->GetTypeName() == type_name) {
			return ability;
		}
	}
	return nullptr;
}
