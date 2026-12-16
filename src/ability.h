#ifndef ABILITY_H_
#define ABILITY_H_

#include <string>

#include "position.h"

class Field;
class Robot;

class Ability {
public:
	virtual ~Ability() = default;

	virtual std::string Describe() const = 0;
	virtual std::string GetTypeName() const = 0;
	virtual int GetEnergyCost() const = 0;
	virtual bool NeedsTarget() const = 0;
	virtual void Upgrade() = 0;
	// сколько раз способность улучшали. способность восстанавливается повтором Upgrade
	virtual int GetUpgradeCount() const = 0;
	virtual bool IsTargetValid(const Robot& user, const Position& target, const Field& field) const = 0;
	virtual bool Use(Robot& user, const Position& target, Field& field) = 0;
};

#endif
