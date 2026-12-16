#ifndef STATUS_H_
#define STATUS_H_

#include <memory>
#include <string>

// действие статуса задает отдельный интерфейс: MovementBlocker, AbilityBlocker, DamageAbsorber, TurnEndEffect
class Status {
public:
	virtual ~Status() = default;

	virtual std::string Describe() const = 0;
	virtual std::string GetTypeName() const = 0;
	// клетка отдает роботу копию, а не свой экземпляр (паттерн Prototype)
	virtual std::shared_ptr<Status> Clone() const = 0;
	virtual bool MergeWith(const Status& other) = 0;
	virtual bool IsExpired() const = 0;
	virtual int GetValue() const = 0;
};

#endif
