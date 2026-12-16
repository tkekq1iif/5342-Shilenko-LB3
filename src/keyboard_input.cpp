#include "keyboard_input.h"

KeyboardInput::KeyboardInput(std::istream& input, const KeyBindings& bindings)
	: input_(input), bindings_(bindings) {}

Command KeyboardInput::ReadCommand() {
	CommandType command = CommandType::kExit;
	bool is_found = false;
	char key = 0;
	while (!is_closed_ && !is_found) {
		if (!input_.get(key) || key == kCtrlCKey) {
			is_closed_ = true;
		} else {
			is_found = bindings_.FindCommand(key, command);
		}
	}
	return Command(is_found ? command : CommandType::kExit);
}
