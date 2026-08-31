#include "error.h"

void throw_error(std::string message)
{
	throw std::runtime_error(message);
}