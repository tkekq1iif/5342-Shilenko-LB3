#include "healing.h"

#include "robot.h"
#include "shield.h"

std::string Healing::Describe() const {
	return std::string("Лечение (энергия ") + std::to_string(kEnergyCost) + ", здоровье +" +
		std::to_string(heal_amount_) + ")";
}

std::string Healing::GetTypeName() const {
	return "healing";
}

int Healing::GetEnergyCost() const {
	return kEnergyCost;
}

bool Healing::NeedsTarget() const {
	return false;
}

void Healing::Upgrade() {
	heal_amount_ += kHealUpgrade;
}

int Healing::GetUpgradeCount() const {
	return (heal_amount_ - kStartHealAmount) / kHealUpgrade;
}

bool Healing::IsTargetValid(const Robot& user, const Position&, const Field&) const {
	return user.IsAlive();
}

bool Healing::Use(Robot& user, const Position& target, Field& field) {
	if (!IsTargetValid(user, target, field)) {
		return false;
	}
	int excess = user.GetHealth() + heal_amount_ - user.GetMaxHealth(); 
	user.RestoreHealth(heal_amount_);
	if (excess > 0) {
		user.AddStatus(std::make_shared<Shield>(excess));
	}
	return true;
}
