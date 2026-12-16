#include "ability_menu.h"

#include "ability.h"
#include "ability_factory.h"
#include "menu_selector.h"
#include "robot.h"

AbilityMenu::AbilityMenu(MenuSelector& menu_selector, AbilityFactory& ability_factory)
	: menu_selector_(menu_selector), ability_factory_(ability_factory) {}

void AbilityMenu::ChooseStartAbility(Robot& player) {
	std::vector<std::shared_ptr<Ability>> abilities = ability_factory_.CreateAllAbilities();
	int index = menu_selector_.Choose("Выберите стартовую способность:", Describe(abilities), false);
	if (index != MenuSelector::kNoChoice) {
		player.AddAbility(abilities[index]);
	}
}

bool AbilityMenu::ChooseRankReward(Robot& player) {
	std::vector<std::shared_ptr<Ability>> abilities = ability_factory_.CreateAllAbilities();
	int index = menu_selector_.Choose("Новый ранг! Выберите награду (отмена - выбрать позже):",
		DescribeRewards(player, abilities), true);
	if (index == MenuSelector::kNoChoice) {
		return false;
	}
	player.AddOrUpgradeAbility(abilities[index]);
	return player.SpendRankReward();
}

int AbilityMenu::ChooseAbilityToUse(const Robot& player) {
	return menu_selector_.Choose("Какую способность использовать?", Describe(player.GetAbilities()), true);
}

std::vector<std::string> AbilityMenu::Describe(const std::vector<std::shared_ptr<Ability>>& abilities) const {
	std::vector<std::string> items;
	for (const std::shared_ptr<Ability>& ability : abilities) {
		items.push_back(ability->Describe());
	}
	return items;
}

std::vector<std::string> AbilityMenu::DescribeRewards(
	const Robot& player, const std::vector<std::shared_ptr<Ability>>& abilities) const {
	std::vector<std::string> items;
	for (const std::shared_ptr<Ability>& ability : abilities) {
		int owned_index = player.FindAbilityIndex(*ability);
		if (owned_index == Robot::kNoAbility) {
			items.push_back("Получить: " + ability->Describe());
		} else {
			items.push_back("Улучшить: " + player.GetAbilities()[owned_index]->Describe());
		}
	}
	return items;
}
