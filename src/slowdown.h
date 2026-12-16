#ifndef SLOWDOWN_H_
#define SLOWDOWN_H_

#include "movement_blocker.h"
#include "status.h"
#include "turn_end_effect.h"

class Slowdown : public Status, public MovementBlocker, public TurnEndEffect {
public:
	explicit Slowdown(int turns = 1);

	std::string Describe() const override;
	std::string GetTypeName() const override;
	std::shared_ptr<Status> Clone() const override;
	bool MergeWith(const Status& other) override;
	bool IsExpired() const override;
	int GetValue() const override;
	bool BlocksMovement() const override;
	void OnTurnEnd(Robot& owner) override;

private:
	int turns_;
	bool is_new_ = false;
};

#endif
