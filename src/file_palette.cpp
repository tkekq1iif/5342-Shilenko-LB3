#include "file_palette.h"

#include <sstream>

#include "config_file.h"
#include "load_error.h"
#include "token_reader.h"

FilePalette::FilePalette(const std::string& path, std::string& warning) {
	try {
		Load(path);
	} catch (const LoadError& error) {
		DefaultPalette::operator=(DefaultPalette()); 
		warning += "Файл палитры " + path + " некорректен (" + error.what() + "), палитра по умолчанию\n";
	}
}

void FilePalette::Load(const std::string& path) {
	for (const std::string& line : ConfigFile(path).ReadLines()) {
		std::istringstream words(line);
		TokenReader reader(words);
		ViewMode mode = static_cast<ViewMode>(reader.ReadName(kViewModeNames));
		Entity entity = static_cast<Entity>(reader.ReadName(kEntityNames));
		std::string symbol = reader.ReadWord();
		if (symbol.size() != 1) {
			throw LoadError("символ \"" + symbol + "\" должен быть одним знаком");
		}
		SetStyle(mode, entity, symbol[0], static_cast<Color>(reader.ReadName(kColorNames)));
	}
}
