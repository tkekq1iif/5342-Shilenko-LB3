#include "slowdown.h"

#include <algorithm>

Slowdown::Slowdown(int turns) : turns_(std::max(0, turns)) {}

std::string Slowdown::Describe() const {
	return std::string("Замедление ") + std::to_string(turns_);
}

std::string Slowdown::GetTypeName() const {
	return "slowdown";
}

std::shared_ptr<Status> Slowdown::Clone() const { 
	std::shared_ptr<Slowdown> copy = std::make_shared<Slowdown>(*this);
	copy->is_new_ = true;
	return copy;
}

bool Slowdown::MergeWith(const Status& other) { 
	const Slowdown* other_slowdown = dynamic_cast<const Slowdown*>(&other);
	if (other_slowdown == nullptr) {
		return false;
	}
	turns_ += other_slowdown->turns_;
	return true;
}

bool Slowdown::IsExpired() const {
	return turns_ <= 0;
}

int Slowdown::GetValue() const {
	return turns_;
}

bool Slowdown::BlocksMovement() const {
	return !IsExpired();
}

void Slowdown::OnTurnEnd(Robot&) {
	// замедление с клетки получено во время шага и не должно кончиться в конце этого же хода,
	// в сохранение этот флаг не пишется: сохраняются только ходы, а флаг сбрасывается в конце хода
	if (is_new_) {
		is_new_ = false;
		return;
	}
	--turns_;
}
