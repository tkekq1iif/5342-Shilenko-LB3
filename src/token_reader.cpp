#include "token_reader.h"

#include "field.h"
#include "load_error.h"

TokenReader::TokenReader(std::istream& input) : input_(input) {}

std::string TokenReader::ReadWord() {
	std::string word;
	if (!(input_ >> word)) {
		throw LoadError("данные неожиданно кончились");
	}
	return word;
}

void TokenReader::Expect(const std::string& word) {
	std::string actual = ReadWord();
	if (actual != word) {
		throw LoadError("ожидалось \"" + word + "\", а в файле \"" + actual + "\"");
	}
}

int TokenReader::ReadNumber(int min, int max) {
	std::string word = ReadWord();
	size_t parsed_length = 0;
	int number = 0;
	try {
		number = std::stoi(word, &parsed_length);
	} catch (const std::logic_error&) { 
		parsed_length = 0;
	}
	if (parsed_length == 0 || parsed_length != word.size()) {
		throw LoadError("\"" + word + "\" не число");
	}
	if (number < min || number > max) {
		throw LoadError("число " + word + " вне границ [" + std::to_string(min) + ", " + std::to_string(max) + "]");
	}
	return number;
}

Position TokenReader::ReadPosition() {
	int row = ReadNumber(0, Field::kMaxSize - 1);
	int column = ReadNumber(0, Field::kMaxSize - 1);
	return Position(row, column);
}
