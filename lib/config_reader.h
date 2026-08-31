#ifndef CONFIG_READER_H
#define CONFIG_READER_H

#include <fstream>
#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include "error.h"
#include "structures.h"

void trim_left(std::string& s);
void trim_right(std::string& s);
void trim(std::string& s);
void read_conf_to_raw(const char* config_file);
std::vector<Device> read_config(const char* config_file);

#endif