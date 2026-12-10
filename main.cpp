#include <iostream>
#include "config_reader.h"
#include "structures.h"
#include "tui.h"
#include <ncurses.h>



int main(int argc, char* argv[])
{	
	const char* CONF_PATH = "./config/config.yml";
	
	std::vector<Device> devices;
	try {
		devices = read_config(argc > 1 ? argv[1] : CONF_PATH);
	}
	catch (const std::exception& e) {
		std::cerr << e.what() << std::endl;
		return 1;
	}

	if (devices.empty()) {
		std::cerr << "No devices in config" << std::endl;
		return 1;
	}

	tui_init(std::string("s5h - SSH Menu"), devices);
	tui_loop();

	return 0;
}
