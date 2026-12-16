#ifndef ROBOT_FACTORY_H_
#define ROBOT_FACTORY_H_

#include <memory>
#include <string>

class AbilityFactory;
class Robot;

class RobotFactory {
public:
	explicit RobotFactory(AbilityFactory& ability_factory);

	std::shared_ptr<Robot> CreatePlayer() const;
	std::shared_ptr<Robot> CreateEnemy(const std::string& name, int rank) const;
	std::shared_ptr<Robot> CreateAlly(const std::string& name, int rank) const;

private:
	void RaiseRank(Robot& robot, int rank) const;

	AbilityFactory& ability_factory_;
};

#endif
