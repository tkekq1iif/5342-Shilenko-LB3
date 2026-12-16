#ifndef ABILITY_MENU_H_
#define ABILITY_MENU_H_

#include <memory>
#include <string>
#include <vector>

class Ability;
class AbilityFactory;
class MenuSelector;
class Robot;

class AbilityMenu {
public:
	AbilityMenu(MenuSelector& menu_selector, AbilityFactory& ability_factory);

	void ChooseStartAbility(Robot& player);
	bool ChooseRankReward(Robot& player);
	int ChooseAbilityToUse(const Robot& player);

private:
	std::vector<std::string> Describe(const std::vector<std::shared_ptr<Ability>>& abilities) const;
	std::vector<std::string> DescribeRewards(
		const Robot& player, const std::vector<std::shared_ptr<Ability>>& abilities) const;

	MenuSelector& menu_selector_;
	AbilityFactory& ability_factory_;
};

#endif
