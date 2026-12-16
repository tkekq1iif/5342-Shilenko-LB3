#ifndef KEY_BINDINGS_H_
#define KEY_BINDINGS_H_

#include <map>

#include "command.h"

// инвариант: у каждой команды из kBindableCommands ровно одна клавиша, клавиши не повторяются
class KeyBindings {
public:
	KeyBindings();
	explicit KeyBindings(const std::map<CommandType, char>& keys);

	char GetKey(CommandType command) const;
	bool FindCommand(char key, CommandType& command) const;

private:
	char ToLower(char key) const;

	std::map<CommandType, char> keys_;
};

#endif
