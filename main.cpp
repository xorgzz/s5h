#include <iostream>
#include "config_reader.h"
#include "structures.h"
#include "tui.h"
#include <ncurses.h>



int main(int argc, char* argv[])
{	
	const char* CONF_PATH = "./config/config.yml";
	
	std::vector<Device> devices;
	if (argc > 1) {
		devices = read_config(argv[1]);
	}
	else {
		devices = read_config(CONF_PATH);
	}

	tui_init(std::string("s5h - SSH Menu"), devices);
	tui_loop();

	return 0;
}
