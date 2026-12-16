#include "save_writer.h"

#include "ability.h"
#include "field.h"
#include "level.h"
#include "robot.h"
#include "status.h"

void SaveWriter::Write(std::ostream& output, GameMode mode, const Level& level) const {
	const Field& field = level.GetField();
	output << "robot_arena_save\n"
		<< "mode " << kGameModeNames[static_cast<int>(mode)] << "\n"
		<< "level " << level.GetNumber() << "\n"
		<< "size " << field.GetWidth() << " " << field.GetHeight() << "\n"
		<< "player ";
	WriteRobot(output, *level.GetPlayer(), field);
	WriteCells(output, field);
	for (const std::shared_ptr<Robot>& robot : level.GetComputerRobots()) {
		if (robot->IsAlive()) {
			output << "robot ";
			WriteRobot(output, *robot, field);
		}
	}
	output << "end\n";
}

void SaveWriter::WriteCells(std::ostream& output, const Field& field) const {
	for (const Position& position : field.GetAllPositions()) {
		if (!field.IsPassable(position)) {
			output << "wall " << position.GetRow() << " " << position.GetColumn() << "\n";
		}
		for (const std::shared_ptr<Status>& status : field.GetCellStatuses(position)) {
			output << "cell " << position.GetRow() << " " << position.GetColumn() << " "
				<< status->GetTypeName() << " " << status->GetValue() << "\n";
		}
	}
}

void SaveWriter::WriteRobot(std::ostream& output, const Robot& robot, const Field& field) const {
	Position position(0, 0);
	field.FindRobot(robot, position);
	output << robot.GetName() << " " << (robot.GetTeam() == Team::kPlayer ? "ally" : "enemy")
		<< " " << position.GetRow() << " " << position.GetColumn()
		<< " " << robot.GetHealth() << " " << robot.GetMaxHealth() << " " << robot.GetAttackPower()
		<< " " << robot.GetEnergy() << " " << robot.GetMaxEnergy()
		<< " " << robot.GetRank() << " " << robot.GetExperience() << " " << robot.GetUnspentRankRewards()
		<< " abilities " << robot.GetAbilities().size();
	for (const std::shared_ptr<Ability>& ability : robot.GetAbilities()) {
		output << " " << ability->GetTypeName() << " " << ability->GetUpgradeCount();
	}
	output << " statuses " << robot.GetStatuses().size();
	for (const std::shared_ptr<Status>& status : robot.GetStatuses()) {
		output << " " << status->GetTypeName() << " " << status->GetValue();
	}
	output << "\n";
}
