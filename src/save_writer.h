#ifndef SAVE_WRITER_H_
#define SAVE_WRITER_H_

#include <ostream>

#include "game_mode.h"

class Field;
class Level;
class Robot;

class SaveWriter {
public:
	void Write(std::ostream& output, GameMode mode, const Level& level) const;

private:
	void WriteCells(std::ostream& output, const Field& field) const;
	void WriteRobot(std::ostream& output, const Robot& robot, const Field& field) const;
};

#endif
