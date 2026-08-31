#ifndef STRUCTURES_H
#define STRUCTURES_H

#include <string>
#include <iostream>

typedef struct {
	int id;
	std::string name;
	std::string comment;
	std::string bash;
} Device;

void flush_device(Device *device);
void print_device(Device *device);
bool is_device_empty(Device *device);

#endif