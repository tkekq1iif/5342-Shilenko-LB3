#ifndef HEALING_H_
#define HEALING_H_

#include "ability.h"

class Healing : public Ability {
public:
	std::string Describe() const override;
	std::string GetTypeName() const override;
	int GetEnergyCost() const override;
	bool NeedsTarget() const override;
	void Upgrade() override;
	int GetUpgradeCount() const override;
	bool IsTargetValid(const Robot& user, const Position& target, const Field& field) const override;
	bool Use(Robot& user, const Position& target, Field& field) override;

private:
	static constexpr int kEnergyCost = 2;
	static constexpr int kHealUpgrade = 2;

	static constexpr int kStartHealAmount = 5;

	int heal_amount_ = kStartHealAmount;
};

#endif
