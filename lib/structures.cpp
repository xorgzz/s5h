#include "structures.h"

void flush_device(Device *device)
{
	*device = Device{};
}

bool is_device_empty(Device *device)
{
	return device->name.empty() && device->comment.empty() && device->bash.empty();
}

void print_device(Device *device)
{
	std::cout << "\nDevice #" << device->id << std::endl;
	std::cout << "  Name: " << device->name << std::endl;
	std::cout << "  Comment: " << device->comment << std::endl;
	std::cout << "  Bash: " << device->bash << std::endl;
	std::cout << "  Group: " << device->group << std::endl;
}