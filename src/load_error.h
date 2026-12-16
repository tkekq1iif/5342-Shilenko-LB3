#ifndef LOAD_ERROR_H_
#define LOAD_ERROR_H_

#include <stdexcept>

class LoadError : public std::runtime_error {
public:
	using std::runtime_error::runtime_error;
};

#endif
