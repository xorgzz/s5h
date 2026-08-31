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

void get_longest_device_name()
{
	size_t top_len = 0;
	for (size_t i=0; i < devices.size(); i++)
		if (devices[i].name.size() > top_len) top_len = devices[i].name.size();

	top_device_len = top_len;
}

void tui_init(const std::string& window_title, std::vector<Device> in_devices)
{
	// init lib values
	tui_title = window_title;
	devices = in_devices;
	get_longest_device_name();


	// init ncurses
	initscr();
	cbreak();
	noecho();
	keypad(stdscr, true);
	curs_set(0);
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
	mvprintw(y, x, message);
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
	int devices_len = static_cast<int>(devices.size());

	// scroll: przesuń start_item tylko gdy cursor wyjeżdża poza widoczne okno
	if (cursor_position < start_item)
		start_item = cursor_position;
	if (cursor_position >= start_item + visible_count)
		start_item = cursor_position - visible_count + 1;

	int max_start = devices_len - visible_count;
	if (max_start < 0) max_start = 0;
	if (start_item > max_start) start_item = max_start;
	if (start_item < 0) start_item = 0;

	// pozycja podświetlenia na ekranie
	tui_cursor_position = cursor_position - start_item;

	// draw scroll bar
	attron(A_REVERSE | A_BOLD);
	if (cursor_position == 0) color_print(y+1, x+w-2, "-", 2);
	else mvprintw(y+1, x+w-2, "^");
	if (cursor_position == devices_len-1) color_print(y+h-2, x+w-2, "-", 2);
	else mvprintw(y+h-2, x+w-2, "v");
	attroff(A_REVERSE | A_BOLD);

	for (int i = 0; i < visible_count; i++) {
		attron(A_REVERSE | A_BOLD);
		mvprintw(y+2+i,x+w-2,"|");
		attroff(A_REVERSE | A_BOLD);

		int idx = start_item + i;
		if (idx < 0 || idx >= devices_len) continue;

		if (i == tui_cursor_position) attron(A_REVERSE | A_BOLD);
		mvprintw(y+2+i, x+2, "%s", devices[idx].name.c_str());
		if (i == tui_cursor_position) attroff(A_REVERSE | A_BOLD);
	}


	// Draw comment
	int dynamic_w = width > 84 ? 80 : width > 64 ? 60 : 40;
	int text_width = dynamic_w - 4;
	std::string comment = devices[cursor_position].comment;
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
	if (width < 50 || height < 24 || static_cast<int>(top_device_len+4) > width) {
		tui_exit();
		std::cout << "Terminal too small to run the app!!" << std::endl;
	}

	// drawing
	box(stdscr, 0, 0);
	if (has_tui_color) attron(COLOR_PAIR(3));
	mvprintw(0, (width-tui_title.size())/2, "[ %s ]", tui_title.c_str());
	if (has_tui_color) attroff(COLOR_PAIR(3));

	draw_menu_at(
		3, // y
		(width-(static_cast<int>(top_device_len+4) > 40 ? static_cast<int>(top_device_len+6) : 40))/2+2, // x
		14, // height static
		static_cast<int>(top_device_len+4) > 40 ? static_cast<int>(top_device_len+6) : 40, // width
		"[ Choose Device ]"
	);

	color_print(height-1, 3, "[ Q/ESC to exit | Use arrows for navigation ]", 2);

	#ifdef DEBUG
		mvprintw(2,0, "width %d ", width);
		mvprintw(3,0, "height %d ", height);
		mvprintw(4,0, "top menu len %d ", static_cast<int>(top_device_len));
		mvprintw(5,0, "cur pos %d ", static_cast<int>(cursor_position));
		mvprintw(6,0, "devices size %d ", static_cast<int>(devices.size()));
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
		#ifdef DEBUG
			mvprintw(0, 0, "char: %c:%d", c,c);
		#endif

		c = getch();
		switch(c) {
			// ACTIONS
			case KEY_UP:
				cursor_position = cursor_position-1 <= 0 ? 0 : cursor_position - 1;
				break;

			case KEY_DOWN:
				cursor_position = cursor_position+1 >= static_cast<int>(devices.size())-1 ? static_cast<int>(devices.size())-1 : cursor_position + 1;
				break;

			case KEY_ENTER:
			case 10:
			case '\r':
				endwin();
				system(devices[cursor_position].bash.c_str());
				refresh();
				break;

			// RESIZE
			case KEY_RESIZE:
				tui_resize_event();
				break;

			// EXIT
			case 'q':
			case 27: // ESC
			case 'Q':
				tui_exit();
				break;
		}
	}
}