#include "default_palette.h"

DefaultPalette::DefaultPalette() {
	for (ViewMode mode : {ViewMode::kBattle, ViewMode::kTargeting}) {
		SetStyle(mode, Entity::kPlayer, '@', Color::kGreen);
		SetStyle(mode, Entity::kAlly, 'A', Color::kCyan);
		SetStyle(mode, Entity::kEnemy, 'E', Color::kRed);
		SetStyle(mode, Entity::kWall, '#', Color::kDefault);
		SetStyle(mode, Entity::kEmpty, '.', Color::kDefault);
		SetStyle(mode, Entity::kStatusCell, '*', Color::kYellow);
	}
	SetStyle(ViewMode::kTargeting, Entity::kEnemy, 'E', Color::kMagenta); 
}

char DefaultPalette::GetSymbol(Entity entity, ViewMode mode) const {
	return styles_.at({mode, entity}).first;
}

Color DefaultPalette::GetColor(Entity entity, ViewMode mode) const {
	return styles_.at({mode, entity}).second;
}

void DefaultPalette::SetStyle(ViewMode mode, Entity entity, char symbol, Color color) {
	styles_[{mode, entity}] = {symbol, color};
}
