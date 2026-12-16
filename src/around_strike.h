#ifndef AROUND_STRIKE_H_
#define AROUND_STRIKE_H_

#include "ability.h"

class AroundStrike : public Ability {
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
	static constexpr int kEnergyCost = 3;
	static constexpr int kDamage = 4;

	static constexpr int kStartRadius = 1;

	int radius_ = kStartRadius;
};

#endif
