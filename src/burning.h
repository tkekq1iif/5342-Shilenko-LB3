#ifndef BURNING_H_
#define BURNING_H_

#include "status.h"
#include "turn_end_effect.h"

class Burning : public Status, public TurnEndEffect {
public:
	explicit Burning(int turns);

	std::string Describe() const override;
	std::string GetTypeName() const override;
	std::shared_ptr<Status> Clone() const override;
	bool MergeWith(const Status& other) override;
	bool IsExpired() const override;
	int GetValue() const override;
	void OnTurnEnd(Robot& owner) override;

private:
	static constexpr int kDamagePerTurn = 2;

	int turns_;
};

#endif
