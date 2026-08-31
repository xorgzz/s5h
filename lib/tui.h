#ifndef TUI_H
#define TUI_H

#include "structures.h"
#include <ncurses.h>
#include <iostream>
#include <string>
#include <vector>

void get_longest_device_name();
void tui_init(const std::string& window_title, std::vector<Device> in_devices);
void color_print(int y, int x, const char* message, int color_id);
void draw_box_at(int y, int x, int h, int w);
void tui_draw_menu();
void tui_resize_event();
void tui_exit();
void tui_loop();

#endif