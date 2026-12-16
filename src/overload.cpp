#include "overload.h"

#include <algorithm>

Overload::Overload(int charges) : charges_(std::clamp(charges, 0, 1)) {}

std::string Overload::Describe() const {
	return "Перегрузка";
}

std::string Overload::GetTypeName() const {
	return "overload";
}

std::shared_ptr<Status> Overload::Clone() const {
	return std::make_shared<Overload>(*this);
}

bool Overload::MergeWith(const Status& other) { // несколько перегрузок действуют как одна, поэтому складывать нечего
	return dynamic_cast<const Overload*>(&other) != nullptr;
}

bool Overload::IsExpired() const {
	return charges_ <= 0;
}

int Overload::GetValue() const {
	return charges_;
}

bool Overload::TryBlockAbility() {
	if (IsExpired()) {
		return false;
	}
	--charges_;
	return true;
}
