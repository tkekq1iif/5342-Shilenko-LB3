#ifndef CONTROLS_FILE_H_
#define CONTROLS_FILE_H_

#include <map>
#include <string>

#include "command.h"
#include "key_bindings.h"

class ControlsFile {
public:
	explicit ControlsFile(const std::string& path);

	KeyBindings Load(std::string& warning) const;

private:
	std::map<CommandType, char> ReadKeys() const;

	std::string path_;
};

#endif
