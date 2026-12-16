#include "config_file.h"

#include <fstream>

#include "load_error.h"

ConfigFile::ConfigFile(const std::string& path) : path_(path) {}

std::vector<std::string> ConfigFile::ReadLines() const {
	std::ifstream file(path_);
	if (!file) {
		throw LoadError("файл " + path_ + " не открывается");
	}
	std::vector<std::string> lines;
	std::string line;
	while (std::getline(file, line)) {
		size_t first = line.find_first_not_of(" \t\r");
		if (first != std::string::npos && line[first] != '#') {
			lines.push_back(line);
		}
	}
	return lines;
}
