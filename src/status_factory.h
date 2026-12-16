#ifndef STATUS_FACTORY_H_
#define STATUS_FACTORY_H_

#include <memory>
#include <string>
#include <vector>

class RandomGenerator;
class Status;

class StatusFactory {
public:
	explicit StatusFactory(RandomGenerator& random);

	std::shared_ptr<Status> CreateRandomStatus();
	std::shared_ptr<Status> Create(const std::string& type_name, int value) const;

private:
	std::vector<std::shared_ptr<Status>> CreateAll(int value) const;

	static constexpr int kCellSlowdownTurns = 1;
	static constexpr int kCellOverloadCharges = 1;
	static constexpr int kCellBurningTurns = 3;
	static constexpr int kCellShieldValue = 2;

	RandomGenerator& random_;
};

#endif
