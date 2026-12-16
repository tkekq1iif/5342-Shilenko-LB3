#ifndef DEFAULT_PALETTE_H_
#define DEFAULT_PALETTE_H_

#include <map>
#include <utility>

#include "palette_style.h"

class DefaultPalette {
public:
	DefaultPalette();

	char GetSymbol(Entity entity, ViewMode mode) const;
	Color GetColor(Entity entity, ViewMode mode) const;

protected:
	void SetStyle(ViewMode mode, Entity entity, char symbol, Color color);

private:
	std::map<std::pair<ViewMode, Entity>, std::pair<char, Color>> styles_;
};

#endif
