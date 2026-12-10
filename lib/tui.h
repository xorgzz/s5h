#ifndef TUI_H
#define TUI_H

#include "structures.h"
#include <ncurses.h>
#include <iostream>
#include <string>
#include <vector>

enum class ItemType { GROUP, DEVICE, BACK };

struct MenuItem {
	ItemType type;
	std::string label;
	std::string comment;
	int device_index; // only for DEVICE
};

void get_longest_label();
void build_menu();
void open_group(const std::string& group);
void close_group();
void tui_init(const std::string& window_title, std::vector<Device> in_devices);
void color_print(int y, int x, const char* message, int color_id);
void draw_box_at(int y, int x, int h, int w, std::string title);
void draw_menu_at(int y, int x, int h, int w, std::string title);
void tui_draw_menu();
void tui_resize_event();
void tui_exit();
void tui_loop();

#endif