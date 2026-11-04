#include "sh1106_util.h"
#include "sh1106_core.h"

bool sh1106_get_pos(int x, int y, sh1106_display_pos_t *pos) {
	if (!pos) {
		return false;
	}

	bool valid_x = (0 <= x) && (x < SH1106_WIDTH);
	bool valid_y = (0 <= y) && (y < SH1106_HEIGHT);
	bool valid_xy = valid_x && valid_y;
	if (!valid_xy) {
		return false;
	}

	pos->page = y / 8;
	pos->byte = x;
	pos->bit = y % 8;

	return true;
}
