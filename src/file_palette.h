#ifndef FILE_PALETTE_H_
#define FILE_PALETTE_H_

#include <string>

#include "default_palette.h"

class FilePalette : public DefaultPalette {
public:
	FilePalette(const std::string& path, std::string& warning);

private:
	void Load(const std::string& path);
};

#endif
