#ifndef LEVEL_READER_H_
#define LEVEL_READER_H_

#include <memory>
#include <string>

#include "position.h"

class Level;
class RandomGenerator;
class Robot;
class TokenReader;

// общий разбор уровня в файле уровней и в файле сохранения (паттерн Template Method):
// стены разбирает сам, игрока и остальные объекты - наследник
class LevelReader {
public:
	explicit LevelReader(RandomGenerator& random);
	virtual ~LevelReader() = default;

protected:
	std::shared_ptr<Level> ReadLevel(TokenReader& reader, int number);
	// данные после слова player. позицию игрока пишет в position
	virtual std::shared_ptr<Robot> ReadPlayer(TokenReader& reader, Position& position) = 0;
	virtual void ReadObject(TokenReader& reader, const std::string& kind, Level& level) = 0;

private:
	RandomGenerator& random_;
};

#endif
