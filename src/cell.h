#ifndef CELL_H_
#define CELL_H_

#include <memory>
#include <vector>

class Robot;
class Status;

class Cell {
public:
	static constexpr int kMaxStatuses = 2;

	bool IsPassable() const;

	bool SetPassable(bool passable);

	bool IsOccupied() const;
	Robot* GetOccupant() const;
	bool SetOccupant(Robot& robot);
	void ClearOccupant();

	bool AddStatus(const std::shared_ptr<Status>& status);
	int GetStatusCount() const;
	const std::vector<std::shared_ptr<Status>>& GetStatuses() const;
	void RemoveStatusAt(int index);

private:
	bool passable_ = true;
	Robot* occupant_ = nullptr; 
	std::vector<std::shared_ptr<Status>> statuses_;
};

#endif
