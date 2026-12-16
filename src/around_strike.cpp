#include "around_strike.h"

#include "field.h"
#include "overload.h"
#include "robot.h"

std::string AroundStrike::Describe() const {
	return std::string("Удар вокруг (энергия ") + std::to_string(kEnergyCost) + ", радиус " +
		std::to_string(radius_) + ", урон " + std::to_string(kDamage) + ")";
}

std::string AroundStrike::GetTypeName() const {
	return "around_strike";
}

int AroundStrike::GetEnergyCost() const {
	return kEnergyCost;
}

bool AroundStrike::NeedsTarget() const {
	return false;
}

void AroundStrike::Upgrade() {
	++radius_;
}

int AroundStrike::GetUpgradeCount() const {
	return radius_ - kStartRadius;
}

bool AroundStrike::IsTargetValid(const Robot& user, const Position&, const Field& field) const {
	return !field.FindEnemyPositions(user, radius_).empty(); 
}

bool AroundStrike::Use(Robot& user, const Position& target, Field& field) {
	if (!IsTargetValid(user, target, field)) {
		return false;
	}
	for (const Position& position : field.FindEnemyPositions(user, radius_)) {
		Robot* enemy = field.GetRobotAt(position);
		user.DealDamage(*enemy, kDamage);
		enemy->AddStatus(std::make_shared<Overload>());
	}
	return true;
}
