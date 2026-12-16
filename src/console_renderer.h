#ifndef CONSOLE_RENDERER_H_
#define CONSOLE_RENDERER_H_

#include <algorithm>
#include <ostream>
#include <string>
#include <vector>

#include "ability.h"
#include "command.h"
#include "field.h"
#include "game_view.h"
#include "key_bindings.h"
#include "key_names.h"
#include "level.h"
#include "palette_style.h"
#include "position.h"
#include "robot.h"
#include "status.h"

template <typename Palette>
class ConsoleRenderer : public GameView {
public:
	ConsoleRenderer(std::ostream& output, const KeyBindings& bindings, const Palette& palette = Palette())
		: output_(output), bindings_(bindings), palette_(palette) {}

	void ShowBattle(const Level& level, const std::string& message) const override {
		RenderBoard(level, nullptr);
		output_ << "\n" << message << "\n";
		RenderHint(MoveKeys() + " - ходить, " + KeyOf(CommandType::kSkip) + " - пропустить ход, " +
			KeyOf(CommandType::kAbility) + " - способность, " + KeyOf(CommandType::kSave) + " - сохранить, " +
			KeyOf(CommandType::kLoad) + " - загрузить, " + KeyOf(CommandType::kMenu) + " - выйти в меню");
	}

	void ShowTargeting(const Level& level, const Position& cursor) const override {
		RenderBoard(level, &cursor);
		output_ << "\nВыберите цель\n";
		RenderHint(MoveKeys() + " - двигать курсор, " + KeyOf(CommandType::kConfirm) + " - выбрать цель, " +
			KeyOf(CommandType::kCancel) + " - отмена");
	}

	void ShowMenu(const std::string& title, const std::vector<std::string>& items, int selected) const override {
		ClearScreen();
		output_ << title << "\n";
		for (int i = 0; i < static_cast<int>(items.size()); ++i) {
			output_ << (i == selected ? "> " : "  ") << items[i] << "\n";
		}
		RenderHint(KeyOf(CommandType::kMoveUp) + "/" + KeyOf(CommandType::kMoveDown) + " - выбор, " +
			KeyOf(CommandType::kConfirm) + " - подтвердить, " + KeyOf(CommandType::kCancel) + " - отмена");
	}

private:
	void ClearScreen() const {
		output_ << "\033[2J\033[H"; 
	}

	// cursor == nullptr - обычный ход, иначе выбор цели
	void RenderBoard(const Level& level, const Position* cursor) const {
		const Field& field = level.GetField();
		const Robot& player = *level.GetPlayer();
		ViewMode mode = cursor == nullptr ? ViewMode::kBattle : ViewMode::kTargeting;
		ClearScreen();
		output_ << "Уровень " << level.GetNumber() << "\n\n";
		RenderGrid(field, player, cursor, mode);
		output_ << Paint(Entity::kPlayer, mode) << " - вы, " << Paint(Entity::kAlly, mode) << " - союзник, "
			<< Paint(Entity::kEnemy, mode) << " - враг, " << Paint(Entity::kWall, mode) << " - стена, "
			<< Paint(Entity::kStatusCell, mode) << " - клетка со статусами\n\n";
		RenderRobotList(field, player, mode);
		RenderAbilities(player);
	}

	void RenderGrid(const Field& field, const Robot& player, const Position* cursor, ViewMode mode) const {
		for (int row = 0; row < field.GetHeight(); ++row) {
			for (int column = 0; column < field.GetWidth(); ++column) {
				Position position(row, column);
				bool is_cursor = cursor != nullptr && position.DistanceTo(*cursor) == 0;
				output_ << (is_cursor ? '[' : ' ') << Paint(EntityOfCell(field, position, player), mode)
					<< (is_cursor ? ']' : ' ');
			}
			output_ << "\n";
		}
	}

	void RenderRobotList(const Field& field, const Robot& player, ViewMode mode) const {
		output_ << "  " << PadRight("Имя", kNameColumnWidth) << PadRight("Ранг", kNumberColumnWidth)
			<< PadRight("Здоровье", kNumberColumnWidth) << PadRight("Атака", kNumberColumnWidth)
			<< PadRight("Энергия", kNumberColumnWidth) << PadRight("Опыт", kNumberColumnWidth) << "Статусы\n";
		for (const Position& position : field.GetRobotPositions()) {
			const Robot& robot = *field.GetRobotAt(position);
			output_ << Paint(EntityOfRobot(robot, player), mode) << ' '
				<< PadRight(robot.GetName(), kNameColumnWidth)
				<< PadRight(std::to_string(robot.GetRank()), kNumberColumnWidth)
				<< PadRight(FormatFraction(robot.GetHealth(), robot.GetMaxHealth()), kNumberColumnWidth)
				<< PadRight(std::to_string(robot.GetAttackPower()), kNumberColumnWidth)
				<< PadRight(FormatFraction(robot.GetEnergy(), robot.GetMaxEnergy()), kNumberColumnWidth)
				<< PadRight(FormatFraction(robot.GetExperience(), robot.GetExperienceToNextRank()), kNumberColumnWidth)
				<< FormatStatuses(robot)
				<< "\n";
		}
	}

	// дополняет пробелами до width символов. std::setw считает байты, и колонки с кириллицей съезжали
	std::string PadRight(const std::string& text, int width) const {
		int length = 0;
		for (char byte : text) {
			if ((static_cast<unsigned char>(byte) & 0xC0) != 0x80) { // байты 10xxxxxx продолжают символ UTF-8
				++length;
			}
		}
		return text + std::string(std::max(1, width - length), ' ');
	}

	void RenderAbilities(const Robot& player) const {
		output_ << "\nСпособности:\n";
		if (player.GetAbilities().empty()) {
			output_ << "  нет\n";
		}
		for (const std::shared_ptr<Ability>& ability : player.GetAbilities()) {
			output_ << "  " << ability->Describe() << "\n";
		}
	}

	void RenderHint(const std::string& hint) const {
		output_ << "\n" << hint << "\n";
		output_.flush();
	}

	std::string Paint(Entity entity, ViewMode mode) const {
		int color_code = kColorCodes[static_cast<int>(palette_.GetColor(entity, mode))];
		return "\033[" + std::to_string(color_code) + "m" + palette_.GetSymbol(entity, mode) + "\033[0m";
	}

	Entity EntityOfCell(const Field& field, const Position& position, const Robot& player) const {
		const Robot* robot = field.GetRobotAt(position);
		if (robot != nullptr) {
			return EntityOfRobot(*robot, player);
		}
		if (!field.IsPassable(position)) {
			return Entity::kWall;
		}
		return field.GetCellStatuses(position).empty() ? Entity::kEmpty : Entity::kStatusCell;
	}

	Entity EntityOfRobot(const Robot& robot, const Robot& player) const {
		if (&robot == &player) {
			return Entity::kPlayer;
		}
		return robot.IsAllyOf(player) ? Entity::kAlly : Entity::kEnemy;
	}

	std::string KeyOf(CommandType command) const {
		return KeyNames().GetName(bindings_.GetKey(command));
	}

	std::string MoveKeys() const {
		return KeyOf(CommandType::kMoveUp) + "/" + KeyOf(CommandType::kMoveLeft) + "/" +
			KeyOf(CommandType::kMoveDown) + "/" + KeyOf(CommandType::kMoveRight);
	}

	std::string FormatFraction(int value, int maximum) const {
		return std::to_string(value) + "/" + std::to_string(maximum);
	}

	std::string FormatStatuses(const Robot& robot) const {
		std::string result;
		for (const std::shared_ptr<Status>& status : robot.GetStatuses()) {
			if (!result.empty()) {
				result += ", ";
			}
			result += status->Describe();
		}
		return result.empty() ? "-" : result;
	}

	static constexpr int kNameColumnWidth = 10;
	static constexpr int kNumberColumnWidth = 9;

	std::ostream& output_;
	KeyBindings bindings_;
	Palette palette_;
};

#endif
