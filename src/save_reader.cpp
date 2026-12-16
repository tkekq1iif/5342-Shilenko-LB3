#include "save_reader.h"

#include <string>

#include "ability.h"
#include "ability_factory.h"
#include "level.h"
#include "load_error.h"
#include "robot.h"
#include "status.h"
#include "status_factory.h"
#include "token_reader.h"

SaveReader::SaveReader(RandomGenerator& random, const AbilityFactory& ability_factory, const StatusFactory& status_factory)
	: LevelReader(random), ability_factory_(ability_factory), status_factory_(status_factory) {}

std::shared_ptr<Level> SaveReader::Read(std::istream& input, GameMode& mode) {
	TokenReader reader(input);
	reader.Expect("robot_arena_save");
	reader.Expect("mode");
	GameMode read_mode = static_cast<GameMode>(reader.ReadName(kGameModeNames));
	reader.Expect("level");
	std::shared_ptr<Level> level = ReadLevel(reader, reader.ReadNumber(1, kMaxLevel));
	mode = read_mode;
	return level;
}

std::shared_ptr<Robot> SaveReader::ReadPlayer(TokenReader& reader, Position& position) {
	std::shared_ptr<Robot> player = ReadRobot(reader, position);
	if (player->GetTeam() != Team::kPlayer) {
		throw LoadError("игрок не может быть врагом");
	}
	return player;
}

void SaveReader::ReadObject(TokenReader& reader, const std::string& kind, Level& level) {
	if (kind == "cell") {
		Position position = reader.ReadPosition();
		std::string type_name = reader.ReadWord();
		std::shared_ptr<Status> status = status_factory_.Create(type_name, reader.ReadNumber(1, kMaxStatusValue));
		if (!level.GetField().AddCellStatus(position, status)) {
			throw LoadError("статус " + type_name + " нельзя положить на клетку");
		}
	} else if (kind == "robot") {
		Position position(0, 0);
		if (!level.AddComputerRobot(ReadRobot(reader, position), position)) {
			throw LoadError("робота нельзя поставить на клетку");
		}
	} else {
		throw LoadError("неизвестное слово \"" + kind + "\"");
	}
}

std::shared_ptr<Robot> SaveReader::ReadRobot(TokenReader& reader, Position& position) const {
	std::string name = reader.ReadWord();
	std::string team = reader.ReadWord();
	if (team != "ally" && team != "enemy") {
		throw LoadError("неизвестная команда робота \"" + team + "\"");
	}
	position = reader.ReadPosition();
	int health = reader.ReadNumber(1, kMaxStat); 
	int max_health = reader.ReadNumber(1, kMaxStat);
	int attack_power = reader.ReadNumber(0, kMaxStat);
	int energy = reader.ReadNumber(0, kMaxStat);
	int max_energy = reader.ReadNumber(1, kMaxStat);
	int rank = reader.ReadNumber(1, kMaxRank);
	int experience = reader.ReadNumber(0, kMaxStat);
	int unspent_rank_rewards = reader.ReadNumber(0, kMaxRank);
	std::shared_ptr<Robot> robot = std::make_shared<Robot>(
		name, team == "ally" ? Team::kPlayer : Team::kEnemy, max_health, attack_power, max_energy);
	if (!robot->Restore(health, energy, rank, experience, unspent_rank_rewards)) {
		throw LoadError("у робота " + name + " здоровье, энергия или опыт вне границ");
	}
	ReadAbilities(reader, *robot);
	ReadStatuses(reader, *robot);
	return robot;
}

void SaveReader::ReadAbilities(TokenReader& reader, Robot& robot) const {
	reader.Expect("abilities");
	int count = reader.ReadNumber(0, kMaxAbilityCount);
	for (int i = 0; i < count; ++i) {
		std::string type_name = reader.ReadWord();
		std::shared_ptr<Ability> ability = ability_factory_.CreateByTypeName(type_name);
		if (ability == nullptr) {
			throw LoadError("неизвестная способность \"" + type_name + "\"");
		}
		int upgrades = reader.ReadNumber(0, kMaxUpgrades);
		for (int upgrade = 0; upgrade < upgrades; ++upgrade) {
			ability->Upgrade();
		}
		if (!robot.AddAbility(ability)) {
			throw LoadError("способность " + type_name + " у робота дважды");
		}
	}
}

void SaveReader::ReadStatuses(TokenReader& reader, Robot& robot) const {
	reader.Expect("statuses");
	int count = reader.ReadNumber(0, kMaxStatusCount);
	for (int i = 0; i < count; ++i) {
		std::string type_name = reader.ReadWord();
		std::shared_ptr<Status> status = status_factory_.Create(type_name, reader.ReadNumber(1, kMaxStatusValue));
		if (!robot.AddStatus(status)) {
			throw LoadError("неизвестный или неверный статус \"" + type_name + "\"");
		}
	}
}
