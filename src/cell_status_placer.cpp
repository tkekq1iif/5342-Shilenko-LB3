#include "cell_status_placer.h"

#include "cell.h"
#include "field.h"
#include "random_generator.h"
#include "status_factory.h"

CellStatusPlacer::CellStatusPlacer(RandomGenerator& random, StatusFactory& status_factory)
	: random_(random), status_factory_(status_factory) {}

void CellStatusPlacer::Fill(Field& field, int status_percent) {
	for (const Position& position : field.GetAllPositions()) {
		if (!field.IsPassable(position) || field.GetRobotAt(position) != nullptr) {
			continue;
		}
		int status_count = ChooseStatusCount(status_percent);
		for (int i = 0; i < status_count; ++i) {
			field.AddCellStatus(position, status_factory_.CreateRandomStatus());
		}
	}
}

int CellStatusPlacer::ChooseStatusCount(int status_percent) {
	if (random_.NextInt(1, kMaxPercent) > status_percent) {
		return 0;
	}
	return random_.NextInt(1, Cell::kMaxStatuses);
}
