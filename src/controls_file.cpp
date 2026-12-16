#include "controls_file.h"

#include <sstream>

#include "config_file.h"
#include "key_names.h"
#include "load_error.h"
#include "token_reader.h"

ControlsFile::ControlsFile(const std::string& path) : path_(path) {}

KeyBindings ControlsFile::Load(std::string& warning) const {
	try {
		return KeyBindings(ReadKeys());
	} catch (const std::exception& error) { 
		warning += "Файл управления " + path_ + " некорректен (" + error.what() + "), управление по умолчанию\n";
		return KeyBindings();
	}
}

std::map<CommandType, char> ControlsFile::ReadKeys() const {
	std::map<CommandType, char> keys;
	for (const std::string& line : ConfigFile(path_).ReadLines()) {
		std::istringstream words(line);
		TokenReader reader(words);
		size_t index = reader.ReadName(kBindableCommandNames);
		std::string key_name = reader.ReadWord();
		char key = 0;
		if (!KeyNames().Parse(key_name, key)) {
			throw LoadError(std::string("у команды ") + kBindableCommandNames[index] + " неверная клавиша");
		}
		if (!keys.emplace(kBindableCommands[index], key).second) {
			throw LoadError(std::string("у команды ") + kBindableCommandNames[index] + " несколько клавиш");
		}
	}
	return keys;
}
