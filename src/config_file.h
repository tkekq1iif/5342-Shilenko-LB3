#ifndef CONFIG_FILE_H_
#define CONFIG_FILE_H_

#include <string>
#include <vector>

class ConfigFile {
public:
	explicit ConfigFile(const std::string& path);

	std::vector<std::string> ReadLines() const;

private:
	std::string path_;
};

#endif
