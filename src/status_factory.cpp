#include "status_factory.h"

#include "burning.h"
#include "overload.h"
#include "random_generator.h"
#include "shield.h"
#include "slowdown.h"

StatusFactory::StatusFactory(RandomGenerator& random) : random_(random) {}

std::shared_ptr<Status> StatusFactory::CreateRandomStatus() {
	std::vector<std::shared_ptr<Status>> cell_statuses = {
		std::make_shared<Slowdown>(kCellSlowdownTurns),
		std::make_shared<Overload>(kCellOverloadCharges),
		std::make_shared<Burning>(kCellBurningTurns),
		std::make_shared<Shield>(kCellShieldValue),
	};
	return cell_statuses[random_.NextInt(0, static_cast<int>(cell_statuses.size()) - 1)];
}

std::shared_ptr<Status> StatusFactory::Create(const std::string& type_name, int value) const {
	for (const std::shared_ptr<Status>& status : CreateAll(value)) {
		if (status->GetTypeName() == type_name) {
			return status;
		}
	}
	return nullptr;
}

std::vector<std::shared_ptr<Status>> StatusFactory::CreateAll(int value) const {
	return {
		std::make_shared<Slowdown>(value),
		std::make_shared<Overload>(value),
		std::make_shared<Burning>(value),
		std::make_shared<Shield>(value),
	};
}
