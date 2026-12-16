#include "key_bindings.h"

#include <cctype>
#include <set>
#include <stdexcept>

#include "key_names.h"

KeyBindings::KeyBindings()
	: KeyBindings(std::map<CommandType, char>{
		{CommandType::kMoveUp, 'w'},
		{CommandType::kMoveDown, 's'},
		{CommandType::kMoveLeft, 'a'},
		{CommandType::kMoveRight, 'd'},
		{CommandType::kSkip, 'x'},
		{CommandType::kAbility, 'f'},
		{CommandType::kConfirm, '\n'},
		{CommandType::kCancel, 'c'},
		{CommandType::kSave, 'k'},
		{CommandType::kLoad, 'l'},
		{CommandType::kMenu, 'q'},
	}) {}

KeyBindings::KeyBindings(const std::map<CommandType, char>& keys) {
	std::set<char> used_keys;
	for (CommandType command : kBindableCommands) {
		auto found = keys.find(command);
		if (found == keys.end()) {
			throw std::invalid_argument("не на все команды назначена клавиша");
		}
		char key = ToLower(found->second);
		if (!used_keys.insert(key).second) {
			throw std::invalid_argument("клавиша " + KeyNames().GetName(key) + " отвечает за несколько команд");
		}
		keys_[command] = key;
	}
}

char KeyBindings::GetKey(CommandType command) const {
	return keys_.at(command);
}

bool KeyBindings::FindCommand(char key, CommandType& command) const {
	for (const auto& [bound_command, bound_key] : keys_) {
		if (bound_key == ToLower(key)) {
			command = bound_command;
			return true;
		}
	}
	return false;
}

char KeyBindings::ToLower(char key) const {
	return static_cast<char>(std::tolower(static_cast<unsigned char>(key)));
}
