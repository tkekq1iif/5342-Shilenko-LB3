#include "random_generator.h"

RandomGenerator::RandomGenerator() : engine_(std::random_device{}()) {}

int RandomGenerator::NextInt(int min, int max) {
	if (max <= min) {
		return min;
	}
	std::uniform_int_distribution<int> distribution(min, max);
	return distribution(engine_);
}
