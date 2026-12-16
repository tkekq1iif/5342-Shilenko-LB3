#ifndef SHIELD_H_
#define SHIELD_H_

#include "damage_absorber.h"
#include "status.h"

class Shield : public Status, public DamageAbsorber {
public:
	explicit Shield(int value);

	std::string Describe() const override;
	std::string GetTypeName() const override;
	std::shared_ptr<Status> Clone() const override;
	bool MergeWith(const Status& other) override;
	bool IsExpired() const override;
	int GetValue() const override;
	int AbsorbDamage(int damage) override;

private:
	int value_;
};

#endif
