#include "key_names.h"

#include <cctype>

bool KeyNames::Parse(const std::string& name, char& key) const {
	for (const auto& [special_name, special_key] : special_keys_) {
		if (name == special_name) {
			key = special_key;
			return true;
		}
	}
	if (name.size() != 1 || !std::isgraph(static_cast<unsigned char>(name[0]))) {
		return false;
	}
	key = name[0];
	return true;
}

std::string KeyNames::GetName(char key) const {
	for (const auto& [special_name, special_key] : special_keys_) {
		if (key == special_key) {
			return special_name;
		}
	}
	return std::string(1, key);
}
