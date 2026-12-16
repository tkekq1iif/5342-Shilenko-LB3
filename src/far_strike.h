#ifndef FAR_STRIKE_H_
#define FAR_STRIKE_H_

#include "ability.h"

class FarStrike : public Ability {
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
	static constexpr int kRange = 3;
	static constexpr int kBurningTurns = 2;
	static constexpr int kDamageUpgrade = 2;

	static constexpr int kStartDamage = 5;

	int damage_ = kStartDamage;
};

#endif
