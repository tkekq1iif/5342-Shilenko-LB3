#include "cell.h"

bool Cell::IsPassable() const {
	return passable_;
}

bool Cell::SetPassable(bool passable) { 
	if (!passable && IsOccupied()) {
		return false;
	}
	passable_ = passable;
	if (!passable_) {
		statuses_.clear();
	}
	return true;
}

bool Cell::IsOccupied() const {
	return occupant_ != nullptr; 
}

Robot* Cell::GetOccupant() const {
	return occupant_;
}

bool Cell::SetOccupant(Robot& robot) {
	if (!passable_ || IsOccupied()) {
		return false;
	}
	occupant_ = &robot;
	return true;
}

void Cell::ClearOccupant() {
	occupant_ = nullptr;
}

bool Cell::AddStatus(const std::shared_ptr<Status>& status) {
	if (status == nullptr || !passable_ || GetStatusCount() >= kMaxStatuses) {
		return false;
	}
	statuses_.push_back(status);
	return true;
}

int Cell::GetStatusCount() const {
	return static_cast<int>(statuses_.size());
}

const std::vector<std::shared_ptr<Status>>& Cell::GetStatuses() const {
	return statuses_;
}

void Cell::RemoveStatusAt(int index) {
	if (index >= 0 && index < GetStatusCount()) {
		statuses_.erase(statuses_.begin() + index);
	}
}
