#include "level_reader.h"

#include <stdexcept>

#include "field.h"
#include "level.h"
#include "load_error.h"
#include "token_reader.h"

LevelReader::LevelReader(RandomGenerator& random) : random_(random) {}

std::shared_ptr<Level> LevelReader::ReadLevel(TokenReader& reader, int number) {
	reader.Expect("size");
	int width = reader.ReadNumber(Field::kMinSize, Field::kMaxSize);
	int height = reader.ReadNumber(Field::kMinSize, Field::kMaxSize);
	reader.Expect("player");
	Position player_position(0, 0);
	std::shared_ptr<Robot> player = ReadPlayer(reader, player_position);
	std::shared_ptr<Level> level;
	try {
		level = std::make_shared<Level>(number, width, height, random_, player, player_position);
	} catch (const std::invalid_argument&) {
		throw LoadError("игрока нельзя поставить на клетку");
	}
	std::string kind = reader.ReadWord();
	while (kind != "end") {
		if (kind == "wall") {
			if (!level->GetField().SetPassable(reader.ReadPosition(), false)) {
				throw LoadError("стену нельзя поставить на клетку");
			}
		} else {
			ReadObject(reader, kind, *level);
		}
		kind = reader.ReadWord();
	}
	if (level->IsWon()) {
		throw LoadError("на уровне нет врагов");
	}
	return level;
}
