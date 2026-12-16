#ifndef KEYBOARD_INPUT_H_
#define KEYBOARD_INPUT_H_

#include <istream>

#include "command_source.h"
#include "key_bindings.h"

class KeyboardInput : public CommandSource {
public:
	KeyboardInput(std::istream& input, const KeyBindings& bindings);

	Command ReadCommand() override;

private:
	static constexpr char kCtrlCKey = '\x03';

	std::istream& input_;
	KeyBindings bindings_;
	bool is_closed_ = false;
};

#endif
