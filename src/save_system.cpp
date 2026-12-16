#include "save_system.h"

#include <fstream>

#include "level.h"
#include "load_error.h"

SaveSystem::SaveSystem(const std::string& path, const SaveWriter& writer, SaveReader& reader)
	: path_(path), writer_(writer), reader_(reader) {}

bool SaveSystem::Save(GameMode mode, const Level& level) {
	std::ofstream file(path_);
	if (!file) {
		return false;
	}
	writer_.Write(file, mode, level);
	file.close(); // ошибка записи может проявиться только при сбросе буфера в close
	return !file.fail();
}

std::shared_ptr<Level> SaveSystem::Load(GameMode& mode) {
	std::ifstream file(path_);
	if (!file) {
		throw LoadError("файл сохранения " + path_ + " не открывается");
	}
	return reader_.Read(file, mode);
}
