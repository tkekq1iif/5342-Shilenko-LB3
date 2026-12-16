#include "teleport.h"

#include <algorithm>

#include "field.h"
#include "robot.h"

std::string Teleport::Describe() const {
	return std::string("Телепортация (энергия ") + std::to_string(energy_cost_) + ", дальность " +
		std::to_string(kRange) + ")";
}

std::string Teleport::GetTypeName() const {
	return "teleport";
}

int Teleport::GetEnergyCost() const {
	return energy_cost_;
}

bool Teleport::NeedsTarget() const {
	return true;
}

void Teleport::Upgrade() { // улучшение удешевляет способность, но не ниже минимума
	energy_cost_ = std::max(kMinEnergyCost, energy_cost_ - 1);
}

int Teleport::GetUpgradeCount() const {
	return kStartEnergyCost - energy_cost_; 
}

bool Teleport::IsTargetValid(const Robot& user, const Position& target, const Field& field) const {
	Position user_position(0, 0);
	return IsFreeCell(target, field) && field.FindRobot(user, user_position) &&
		user_position.DistanceTo(target) <= kRange;
}

bool Teleport::Use(Robot& user, const Position& target, Field& field) {
	Position user_position(0, 0);
	if (!field.FindRobot(user, user_position) || !IsFreeCell(target, field) ||
		user_position.DistanceTo(target) > kRange) {
		return false;
	}
	return field.MoveRobot(user_position, target); 
}

bool Teleport::IsFreeCell(const Position& target, const Field& field) const {
	return field.Contains(target) && field.IsPassable(target) && field.GetRobotAt(target) == nullptr;
}
