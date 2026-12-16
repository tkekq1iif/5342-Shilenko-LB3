#include "far_strike.h"

#include "burning.h"
#include "field.h"
#include "robot.h"

std::string FarStrike::Describe() const {
	return std::string("Дальний удар (энергия ") + std::to_string(kEnergyCost) + ", дальность " +
		std::to_string(kRange) + ", урон " + std::to_string(damage_) + ")";
}

std::string FarStrike::GetTypeName() const {
	return "far_strike";
}

int FarStrike::GetEnergyCost() const {
	return kEnergyCost;
}

bool FarStrike::NeedsTarget() const {
	return true;
}

void FarStrike::Upgrade() {
	damage_ += kDamageUpgrade;
}

int FarStrike::GetUpgradeCount() const {
	return (damage_ - kStartDamage) / kDamageUpgrade;
}

bool FarStrike::IsTargetValid(const Robot& user, const Position& target, const Field& field) const {
	for (const Position& position : field.FindEnemyPositions(user, kRange)) {
		if (position.GetRow() == target.GetRow() && position.GetColumn() == target.GetColumn()) {
			return true;
		}
	}
	return false;
}

bool FarStrike::Use(Robot& user, const Position& target, Field& field) {
	if (!IsTargetValid(user, target, field)) {
		return false;
	}
	Robot* enemy = field.GetRobotAt(target);
	user.DealDamage(*enemy, damage_);
	enemy->AddStatus(std::make_shared<Burning>(kBurningTurns));
	return true;
}
