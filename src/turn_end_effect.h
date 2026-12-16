#ifndef TURN_END_EFFECT_H_
#define TURN_END_EFFECT_H_

class Robot;

class TurnEndEffect {
public:
	virtual ~TurnEndEffect() = default;

	virtual void OnTurnEnd(Robot& owner) = 0;
};

#endif
