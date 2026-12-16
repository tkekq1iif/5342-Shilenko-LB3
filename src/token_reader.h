#ifndef TOKEN_READER_H_
#define TOKEN_READER_H_

#include <array>
#include <istream>
#include <string>

#include "load_error.h"
#include "position.h"

class TokenReader {
public:
	explicit TokenReader(std::istream& input);

	std::string ReadWord();
	void Expect(const std::string& word);
	int ReadNumber(int min, int max);
	Position ReadPosition();
	template <size_t kCount>
	size_t ReadName(const std::array<const char*, kCount>& names) {
		std::string word = ReadWord();
		for (size_t i = 0; i < kCount; ++i) {
			if (word == names[i]) {
				return i;
			}
		}
		throw LoadError("неизвестное имя \"" + word + "\"");
	}

private:
	std::istream& input_;
};

#endif
