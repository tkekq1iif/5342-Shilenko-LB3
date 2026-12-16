#ifndef SAVE_SYSTEM_H_
#define SAVE_SYSTEM_H_

#include <memory>
#include <string>

#include "game_saver.h"
#include "save_reader.h"
#include "save_writer.h"

class Level;

class SaveSystem : public GameSaver {
public:
	SaveSystem(const std::string& path, const SaveWriter& writer, SaveReader& reader);

	bool Save(GameMode mode, const Level& level) override;
	std::shared_ptr<Level> Load(GameMode& mode);

private:
	std::string path_;
	const SaveWriter& writer_;
	SaveReader& reader_;
};

#endif
