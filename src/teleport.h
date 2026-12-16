#ifndef TELEPORT_H_
#define TELEPORT_H_

#include "ability.h"

class Teleport : public Ability {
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
	bool IsFreeCell(const Position& target, const Field& field) const;

	static constexpr int kRange = 5;
	static constexpr int kMinEnergyCost = 1;

	static constexpr int kStartEnergyCost = 3;

	int energy_cost_ = kStartEnergyCost;
};

#endif
