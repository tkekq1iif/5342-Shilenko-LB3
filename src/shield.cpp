#include "shield.h"

#include <algorithm>

Shield::Shield(int value) : value_(std::max(0, value)) {}

std::string Shield::Describe() const {
	return std::string("Щит ") + std::to_string(value_);
}

std::string Shield::GetTypeName() const {
	return "shield";
}

std::shared_ptr<Status> Shield::Clone() const {
	return std::make_shared<Shield>(*this);
}

bool Shield::MergeWith(const Status& other) { 
	const Shield* other_shield = dynamic_cast<const Shield*>(&other);
	if (other_shield == nullptr) {
		return false;
	}
	value_ += other_shield->value_;
	return true;
}

bool Shield::IsExpired() const {
	return value_ <= 0;
}

int Shield::GetValue() const {
	return value_;
}

int Shield::AbsorbDamage(int damage) {
	if (damage <= value_) { // удар погашен полностью, щит остается как был
		return 0;
	}
	int damage_left = damage - value_;
	value_ = 0;
	return damage_left;
}
