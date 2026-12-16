#ifndef ABILITY_FACTORY_H_
#define ABILITY_FACTORY_H_

#include <memory>
#include <string>
#include <vector>

class Ability;
class RandomGenerator;

class AbilityFactory {
public:
	explicit AbilityFactory(RandomGenerator& random);

	std::vector<std::shared_ptr<Ability>> CreateAllAbilities() const;
	std::shared_ptr<Ability> CreateRandomEnemyAbility();
	std::shared_ptr<Ability> CreateByTypeName(const std::string& type_name) const;

private:
	RandomGenerator& random_;
};

#endif
