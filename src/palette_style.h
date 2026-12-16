#ifndef PALETTE_STYLE_H_
#define PALETTE_STYLE_H_

#include <array>

enum class Entity {
	kPlayer,
	kAlly,
	kEnemy,
	kWall,
	kEmpty,
	kStatusCell,
};

enum class ViewMode {
	kBattle,
	kTargeting,
};

enum class Color {
	kDefault,
	kBlack,
	kRed,
	kGreen,
	kYellow,
	kBlue,
	kMagenta,
	kCyan,
	kWhite,
};

constexpr std::array<const char*, 6> kEntityNames = {"player", "ally", "enemy", "wall", "empty", "status_cell"};
constexpr std::array<const char*, 2> kViewModeNames = {"battle", "targeting"};
constexpr std::array<const char*, 9> kColorNames = {
	"default", "black", "red", "green", "yellow", "blue", "magenta", "cyan", "white"};
constexpr std::array<int, 9> kColorCodes = {39, 30, 31, 32, 33, 34, 35, 36, 37};

#endif
