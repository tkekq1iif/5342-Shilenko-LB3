#ifndef KEY_NAMES_H_
#define KEY_NAMES_H_

#include <string>
#include <utility>
#include <vector>

class KeyNames {
public:
	bool Parse(const std::string& name, char& key) const;
	std::string GetName(char key) const;

private:
	const std::vector<std::pair<std::string, char>> special_keys_ = {
		{"enter", '\n'},
		{"space", ' '},
		{"tab", '\t'},
		{"esc", '\x1b'},
	};
};

#endif
