#include "sh1106_gfx.h"
#include "sh1106_core.h"

#include <stdlib.h>
#include <string.h>

void sh1106_fill_screen(sh1106_t *disp, sh1106_color_t color) {
	if (!disp) {
		return;
	}

	if (color == SH1106_INVERT) {
		uint8_t *byte_buffer = (uint8_t *)disp->buffer;
		size_t len = sizeof(disp->buffer);
		for (size_t i = 0; i < len; i++) {
			byte_buffer[i] = ~byte_buffer[i];
		}
		return;
	}

	switch (color) {
	case SH1106_BLACK:
		memset(disp->buffer, 0, sizeof(disp->buffer));
		break;
	case SH1106_WHITE:
		memset(disp->buffer, 0xFF, sizeof(disp->buffer));
		break;
	default:
		break;
	}
}

void sh1106_draw_line(sh1106_t *disp, int x0, int y0, int x1, int y1, sh1106_color_t color) {
	/* This particular function follows a generalised Breneham's Line Algorithm.
	 * Altough, I understand it for all 8 octants individually, putting it in one generalised algorithms was not
	 * something for me :(
	 *  Therefore, I used ChatGPT's help to implement this.
	 */

	if (!disp) {
		return;
	}

	int dx = abs(x1 - x0);
	int dy = abs(y1 - y0);

	int dir_x = (x0 < x1) ? 1 : -1;
	int dir_y = (y0 < y1) ? 1 : -1;

	int err = dx - dy;
	int x = x0, y = y0;
	while (true) {
		sh1106_set_pixel(disp, x, y, color);
		if ((x == x1) && (y == y1)) {
			break;
		}

		int e2 = 2 * err;
		if (-dy < e2) {
			err -= dy;
			x += dir_x;
		}
		if (e2 < dx) {
			err += dx;
			y += dir_y;
		}
	}
}

void sh1106_draw_hline(sh1106_t *disp, int x, int y, int width, sh1106_color_t color) {
	if (!disp) {
		return;
	}
	if (width <= 0) {
		return;
	}

	sh1106_draw_line(disp, x, y, (x + width - 1), y, color);
}

void sh1106_draw_vline(sh1106_t *disp, int x, int y, int height, sh1106_color_t color) {
	if (!disp) {
		return;
	}
	if (height <= 0) {
		return;
	}

	sh1106_draw_line(disp, x, y, x, (y + height - 1), color);
}

void sh1106_draw_rect(sh1106_t *disp, int x, int y, int width, int height, sh1106_color_t color) {
	if (!disp) {
		return;
	}
	if (width <= 0 || height <= 0) {
		return;
	}

	sh1106_draw_hline(disp, x, y, width, color);
	sh1106_draw_hline(disp, x, (y + height - 1), width, color);
	sh1106_draw_vline(disp, x, y, height, color);
	sh1106_draw_vline(disp, (x + width - 1), y, height, color);
}

void sh1106_fill_rect(sh1106_t *disp, int x, int y, int width, int height, sh1106_color_t color) {
	if (!disp) {
		return;
	}

	for (int i = 0; i < height; i++) {
		sh1106_draw_hline(disp, x, (y + i), width, color);
	}
}

void sh1106_draw_bitmap(sh1106_t *disp, const uint8_t *bitmap) {
	if (!disp) {
		return;
	}

	/* Tmp implementation. */
	memcpy(disp->buffer, bitmap, 1024);
}
