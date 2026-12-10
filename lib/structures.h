#ifndef STRUCTURES_H
#define STRUCTURES_H

#include <string>
#include <iostream>

#define ROOT_GROUP "root"

struct Device {
	int id = 0;
	std::string name;
	std::string comment;
	std::string bash;
	std::string group = ROOT_GROUP;
};

void flush_device(Device *device);
void print_device(Device *device);
bool is_device_empty(Device *device);

#endif