#ifndef COMMAND_SOURCE_H_
#define COMMAND_SOURCE_H_

#include "command.h"

class CommandSource {
public:
	virtual ~CommandSource() = default;

	// после kExit все следующие вызовы тоже возвращают kExit
	virtual Command ReadCommand() = 0;
};

#endif
