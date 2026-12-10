#include "tui.h"

int height = 0;
int width = 0;
int cursor_position = 0;
int tui_cursor_position = 0;
int start_item = 0;
size_t top_device_len = 0;
bool is_tui_running = false;
bool has_tui_color = false;
std::string tui_title = "";
std::vector<Device> devices;
std::vector<MenuItem> items;              // items of the current view
std::string current_group = ROOT_GROUP;
int root_cursor_position = 0;             // restored after leaving a group

// longest text that has to fit in the menu box
void get_longest_label()
{
	size_t top_len = 0;
	for (const Device& d : devices) {
		if (d.name.size() > top_len) top_len = d.name.size();
		// "[+] name" and "[ name ]" are both name + 4
		if (d.group != ROOT_GROUP && d.group.size() + 4 > top_len) top_len = d.group.size() + 4;
	}
	top_device_len = top_len;
}

void build_menu()
{
	items.clear();

	if (current_group == ROOT_GROUP) {
		// groups first, in order of first appearance in config
		std::vector<std::string> groups;
		std::vector<int> counts;
		for (const Device& d : devices) {
			if (d.group == ROOT_GROUP) continue;
			size_t i = 0;
			while (i < groups.size() && groups[i] != d.group) i++;
			if (i == groups.size()) {
				groups.push_back(d.group);
				counts.push_back(0);
			}
			counts[i]++;
		}
		for (size_t i = 0; i < groups.size(); i++)
			items.push_back({ItemType::GROUP, groups[i], "Group, devices: " + std::to_string(counts[i]), -1});
	}
	else {
		items.push_back({ItemType::BACK, "..", "Back to main menu", -1});
	}

	for (size_t i = 0; i < devices.size(); i++)
		if (devices[i].group == current_group)
			items.push_back({ItemType::DEVICE, devices[i].name, devices[i].comment, static_cast<int>(i)});
}

void open_group(const std::string& group)
{
	std::string name = group; // copy, build_menu() clears items
	root_cursor_position = cursor_position;
	current_group = name;
	build_menu();
	cursor_position = 1; // first device, below ".."
	start_item = 0;
}

void close_group()
{
	current_group = ROOT_GROUP;
	build_menu();
	cursor_position = root_cursor_position;
	start_item = 0;
}

void tui_init(const std::string& window_title, std::vector<Device> in_devices)
{
	// init lib values
	tui_title = window_title;
	devices = in_devices;
	get_longest_label();
	current_group = ROOT_GROUP;
	cursor_position = 0;
	build_menu();


	// init ncurses
	initscr();
	cbreak();
	noecho();
	keypad(stdscr, true);
	curs_set(0);
	set_escdelay(25);
	if (has_colors()) {
		start_color();
		has_tui_color = true;
		init_pair(1, COLOR_WHITE, COLOR_BLACK);
		init_pair(2, COLOR_YELLOW, COLOR_BLACK);
		init_pair(3, COLOR_GREEN, COLOR_BLACK);
		init_pair(4, COLOR_CYAN, COLOR_BLACK);
	}

	// start tui
	is_tui_running = true;
	tui_draw_menu();
}

void color_print(int y, int x, const char* message, int color_id)
{
	if (has_tui_color) attron(COLOR_PAIR(color_id));
	mvprintw(y, x, "%s", message);
	if (has_tui_color) attroff(COLOR_PAIR(color_id));
}

void draw_box_at(int y, int x, int h, int w, std::string title)
{
	mvhline(y, x, 0, w);              // up
	mvhline(y + h - 1, x, 0, w);      // down
	mvvline(y, x, 0, h);              // left
	mvvline(y, x + w - 1, 0, h);      // rigth

	mvaddch(y, x, ACS_ULCORNER);
	mvaddch(y, x + w - 1, ACS_URCORNER);
	mvaddch(y + h - 1, x, ACS_LLCORNER);
	mvaddch(y + h - 1, x + w - 1, ACS_LRCORNER);
	
	if (static_cast<int>(title.size()) > 0 && static_cast<int>(title.size()) + 3 < width)
		color_print(y, (w-title.size())/2+x, title.c_str(), 4);
}

void draw_menu_at(int y, int x, int h, int w, std::string title)
{
	draw_box_at(y, x, h, w, title);

	int visible_count = h - 4;
	int items_len = static_cast<int>(items.size());

	// scroll: przesuń start_item tylko gdy cursor wyjeżdża poza widoczne okno
	if (cursor_position < start_item)
		start_item = cursor_position;
	if (cursor_position >= start_item + visible_count)
		start_item = cursor_position - visible_count + 1;

	int max_start = items_len - visible_count;
	if (max_start < 0) max_start = 0;
	if (start_item > max_start) start_item = max_start;
	if (start_item < 0) start_item = 0;

	// pozycja podświetlenia na ekranie
	tui_cursor_position = cursor_position - start_item;

	// draw scroll bar
	attron(A_REVERSE | A_BOLD);
	if (cursor_position == 0) color_print(y+1, x+w-2, "-", 2);
	else mvprintw(y+1, x+w-2, "^");
	if (cursor_position == items_len-1) color_print(y+h-2, x+w-2, "-", 2);
	else mvprintw(y+h-2, x+w-2, "v");
	attroff(A_REVERSE | A_BOLD);

	for (int i = 0; i < visible_count; i++) {
		attron(A_REVERSE | A_BOLD);
		mvprintw(y+2+i,x+w-2,"|");
		attroff(A_REVERSE | A_BOLD);

		int idx = start_item + i;
		if (idx < 0 || idx >= items_len) continue;

		if (i == tui_cursor_position) attron(A_REVERSE | A_BOLD);
		const char* prefix = items[idx].type == ItemType::GROUP ? "[+] " : "";
		mvprintw(y+2+i, x+2, "%s%s", prefix, items[idx].label.c_str());
		if (i == tui_cursor_position) attroff(A_REVERSE | A_BOLD);
	}


	// Draw comment
	int dynamic_w = width > 84 ? 80 : width > 64 ? 60 : 40;
	int text_width = dynamic_w - 4;
	std::string comment = items[cursor_position].comment;
	int message_len = static_cast<int>(comment.size());
	int dynamic_h = message_len / text_width + 3;
	int comment_x = (width-dynamic_w)/2+2;

	draw_box_at(y+h+1, comment_x, dynamic_h, dynamic_w, "[ Comment ]");

	int pos = 0;
	int line_no = 0;
	while (pos < message_len) {
		bool has_more = (message_len - pos) > text_width;
		int chunk_len = has_more ? text_width - 1 : message_len - pos; // -1 na miejsce dla '-'
		std::string line = comment.substr(pos, chunk_len);
		if (has_more) {
			line += "-";
		}
		int line_x = comment_x + 2 + (text_width - static_cast<int>(line.size())) / 2;
		mvprintw(y+h+2+line_no, line_x, "%s", line.c_str());
		pos += chunk_len;
		line_no++;
	}
}

void tui_draw_menu()
{	
	// window size check
	getmaxyx(stdscr, height, width);
	int label_w = static_cast<int>(top_device_len);
	int menu_w = label_w + 4 > 40 ? label_w + 6 : 40;
	if (width < 50 || height < 24 || menu_w + 2 > width) {
		tui_exit();
		std::cout << "Terminal too small to run the app!!" << std::endl;
		return;
	}

	// drawing
	box(stdscr, 0, 0);
	if (has_tui_color) attron(COLOR_PAIR(3));
	mvprintw(0, (width-tui_title.size())/2, "[ %s ]", tui_title.c_str());
	if (has_tui_color) attroff(COLOR_PAIR(3));

	std::string menu_title = current_group == ROOT_GROUP ? "[ Choose Device ]" : "[ " + current_group + " ]";
	draw_menu_at(3, (width-menu_w)/2+2, 14, menu_w, menu_title);

	color_print(height-1, 3, current_group == ROOT_GROUP
		? "[ Q/ESC to exit | Use arrows for navigation ]"
		: "[ Q to exit | ESC/Left to go back ]", 2);

	#ifdef DEBUG
		mvprintw(2,0, "width %d ", width);
		mvprintw(3,0, "height %d ", height);
		mvprintw(4,0, "top menu len %d ", static_cast<int>(top_device_len));
		mvprintw(5,0, "cur pos %d ", static_cast<int>(cursor_position));
		mvprintw(6,0, "items size %d ", static_cast<int>(items.size()));
	#endif
}

void tui_resize_event()
{
	endwin();
	refresh();
	clear();
	tui_draw_menu();
}

void tui_exit()
{
	endwin();
	is_tui_running = false;
	system("clear");
}

void tui_loop()
{	
	int c = 0;
	while(is_tui_running) {
		clear();
		tui_draw_menu();
		if (!is_tui_running) break;
		#ifdef DEBUG
			mvprintw(0, 0, "char: %c:%d", c,c);
		#endif

		c = getch();
		int last = static_cast<int>(items.size()) - 1;
		switch(c) {
			// ACTIONS
			case KEY_UP:
				if (cursor_position > 0) cursor_position--;
				break;

			case KEY_DOWN:
				if (cursor_position < last) cursor_position++;
				break;

			case KEY_ENTER:
			case 10:
			case '\r':
				if (items[cursor_position].type == ItemType::GROUP) {
					open_group(items[cursor_position].label);
				}
				else if (items[cursor_position].type == ItemType::BACK) {
					close_group();
				}
				else {
					endwin();
					system(devices[items[cursor_position].device_index].bash.c_str());
					refresh();
				}
				break;

			// BACK
			case KEY_LEFT:
			case KEY_BACKSPACE:
			case 127:
				if (current_group != ROOT_GROUP) close_group();
				break;

			// RESIZE
			case KEY_RESIZE:
				tui_resize_event();
				break;

			// ESC: back in group, exit in root
			case 27:
				if (current_group != ROOT_GROUP) close_group();
				else tui_exit();
				break;

			case 'q':
			case 'Q':
				tui_exit();
				break;
		}
	}
}
