#ifndef OVERLOAD_H_
#define OVERLOAD_H_

#include "ability_blocker.h"
#include "status.h"

class Overload : public Status, public AbilityBlocker {
public:
	explicit Overload(int charges = 1);

	std::string Describe() const override;
	std::string GetTypeName() const override;
	std::shared_ptr<Status> Clone() const override;
	bool MergeWith(const Status& other) override;
	bool IsExpired() const override;
	int GetValue() const override;
	bool TryBlockAbility() override;

private:
	int charges_; 
};

#endif
