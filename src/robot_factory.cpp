#include "robot_factory.h"

#include "ability_factory.h"
#include "robot.h"

RobotFactory::RobotFactory(AbilityFactory& ability_factory) : ability_factory_(ability_factory) {}

std::shared_ptr<Robot> RobotFactory::CreatePlayer() const {
	return std::make_shared<Robot>("Player", Team::kPlayer, 30, 6, 6);
}

std::shared_ptr<Robot> RobotFactory::CreateEnemy(const std::string& name, int rank) const {
	std::shared_ptr<Robot> enemy = std::make_shared<Robot>(name, Team::kEnemy, 12, 3, 5);
	enemy->AddAbility(ability_factory_.CreateRandomEnemyAbility());
	RaiseRank(*enemy, rank);
	while (enemy->SpendRankReward()) {
		enemy->AddOrUpgradeAbility(ability_factory_.CreateRandomEnemyAbility());
	}
	return enemy;
}

std::shared_ptr<Robot> RobotFactory::CreateAlly(const std::string& name, int rank) const {
	std::shared_ptr<Robot> ally = std::make_shared<Robot>(name, Team::kPlayer, 20, 3, 5);
	RaiseRank(*ally, rank);
	return ally;
}

void RobotFactory::RaiseRank(Robot& robot, int rank) const {
	while (robot.GetRank() < rank) {
		robot.GainExperience(robot.GetExperienceToNextRank() - robot.GetExperience());
	}
}
