#include "config_reader.h"

std::string Raw_config_file;

void trim_left(std::string& s)  { s.erase(0, s.find_first_not_of(" \t\n\r\f\v")); }
void trim_right(std::string& s) { s.erase(s.find_last_not_of(" \t\n\r\f\v") + 1); }

void trim(std::string& s)
{
	trim_right(s);	
	trim_left(s);	
}

void read_conf_to_raw(const char* config_file)
{
	std::ifstream file(config_file);
	if (!file) throw_error(std::string("Could not open file: ") + config_file);

	std::string line;
	while (std::getline(file, line)) {
		Raw_config_file += line;
		Raw_config_file += '\n';
	}
}

std::vector<Device> read_config(const char* config_file)
{
	read_conf_to_raw(config_file);
	std::istringstream iss(Raw_config_file);
	std::string line;

	std::vector<Device> devices;
	Device tmp_device;
	int dev_id_counter = 0;

	while (std::getline(iss, line)) {
		trim(line);

		// skip lines that are redundant
		size_t comment_position = line.find('#');
		if (comment_position != std::string::npos) {
			line = line.substr(0, comment_position);
		}
		if (line.find(':') == std::string::npos) continue;
		if (line.empty()) continue;

		// process valueable lines
		if (line[0] == '-') {
			if (dev_id_counter) devices.push_back(tmp_device);
			flush_device(&tmp_device);
			tmp_device.id = dev_id_counter;
			dev_id_counter++;

			line = line.substr(1);
			trim_left(line);
		}

		std::string key = line.substr(0, line.find(':'));
		std::string value = line.substr(line.find(':')+1);
		trim(value);

		if (key == "name")
			tmp_device.name = value;
		else if (key == "comment")
			tmp_device.comment = value;
		else if (key == "bash")
			tmp_device.bash = value;
		else if (key == "group")
			tmp_device.group = value.empty() ? ROOT_GROUP : value;
		else
			throw_error("Unknown key in config");


	}
	if (!is_device_empty(&tmp_device))
		devices.push_back(tmp_device);

	return devices;
}