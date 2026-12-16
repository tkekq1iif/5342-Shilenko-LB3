#include "burning.h"

#include <algorithm>

#include "robot.h"

Burning::Burning(int turns) : turns_(std::max(0, turns)) {}

std::string Burning::Describe() const {
	return std::string("Горение ") + std::to_string(turns_);
}

std::string Burning::GetTypeName() const {
	return "burning";
}

std::shared_ptr<Status> Burning::Clone() const {
	return std::make_shared<Burning>(*this);
}

bool Burning::MergeWith(const Status& other) { 
	const Burning* other_burning = dynamic_cast<const Burning*>(&other);
	if (other_burning == nullptr) {
		return false;
	}
	turns_ += other_burning->turns_;
	return true;
}

bool Burning::IsExpired() const {
	return turns_ <= 0;
}

int Burning::GetValue() const {
	return turns_;
}

void Burning::OnTurnEnd(Robot& owner) {
	if (IsExpired()) {
		return;
	}
	owner.TakeDamage(kDamagePerTurn); // урон идет через TakeDamage, поэтому щит его гасит
	--turns_;
}
