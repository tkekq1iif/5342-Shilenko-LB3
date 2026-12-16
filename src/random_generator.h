#ifndef RANDOM_GENERATOR_H_
#define RANDOM_GENERATOR_H_

#include <random>

class RandomGenerator {
public:
	RandomGenerator();

	int NextInt(int min, int max);

private:
	std::mt19937 engine_;
};

#endif
