#include "demo.h"
#include "log.h"
#include "sh1106_core.h"
#include "sh1106_gfx.h"

#include <pico/time.h>
#include <pico/types.h>
#include <stdlib.h>

#define DELAY_MS 500

void demo_core_display(sh1106_t *disp) {
	assert(disp);

	for (int i = 0; i < 10; i++) {
		sh1106_fill_screen(disp, SH1106_INVERT);
		sh1106_flush(disp);
		sleep_ms(DELAY_MS);
	}
}

void demo_core_contrast(sh1106_t *disp) {
	assert(disp);

	sh1106_fill_screen(disp, SH1106_WHITE);
	sh1106_flush(disp);

	sh1106_set_contrast(disp, 0);
	sleep_ms(DELAY_MS);
	sh1106_set_contrast(disp, 50);
	sleep_ms(DELAY_MS);
	sh1106_set_contrast(disp, 100);
	sleep_ms(DELAY_MS);
	sh1106_set_contrast(disp, 150);
	sleep_ms(DELAY_MS);
	sh1106_set_contrast(disp, 200);
	sleep_ms(DELAY_MS);
	sh1106_set_contrast(disp, 255);
	sleep_ms(DELAY_MS);
}

void demo_core_screen(sh1106_t *disp) {
	assert(disp);

	for (int i = 0; i < 10; i++) {
		sh1106_fill_screen(disp, SH1106_INVERT);
		sh1106_flush(disp);
		sleep_ms(DELAY_MS);
	}
}

void demo_core_pixel(sh1106_t *disp) {
	assert(disp);

	absolute_time_t start = get_absolute_time();
	absolute_time_t end = delayed_by_ms(start, 7000);
	srand(start);
	while (true) {
		absolute_time_t now = get_absolute_time();
		if (absolute_time_diff_us(now, end) <= 0) {
			break;
		}

		for (int i = 0; i < 5; i++) {
			int x = rand() % SH1106_WIDTH;
			sleep_ms(1);
			int y = rand() % SH1106_HEIGHT;
			sh1106_set_pixel(disp, x, y, SH1106_INVERT);
		}
		sh1106_flush(disp);
	}
}

void demo_gfx_line(sh1106_t *disp) {
	assert(disp);

	absolute_time_t start = get_absolute_time();
	absolute_time_t end = delayed_by_ms(start, 7000);
	srand(start);
	while (true) {
		absolute_time_t now = get_absolute_time();
		if (absolute_time_diff_us(now, end) <= 0) {
			break;
		}

		int x0 = rand() % SH1106_WIDTH;
		sleep_ms(1);
		int y0 = rand() % SH1106_HEIGHT;
		sleep_ms(1);
		int x1 = rand() % SH1106_WIDTH;
		sleep_ms(1);
		int y1 = rand() % SH1106_HEIGHT;

		sh1106_draw_line(disp, x0, y0, x1, y1, SH1106_INVERT);
		sh1106_flush(disp);
		sleep_ms(100);
	}
}

void demo_gfx_hline(sh1106_t *disp) {
	assert(disp);

	absolute_time_t start = get_absolute_time();
	absolute_time_t end = delayed_by_ms(start, 7000);
	srand(start);
	while (true) {
		absolute_time_t now = get_absolute_time();
		if (absolute_time_diff_us(now, end) <= 0) {
			break;
		}

		int x0 = rand() % SH1106_WIDTH;
		sleep_ms(1);
		int y0 = rand() % SH1106_HEIGHT;
		int width = rand() % 60;

		sh1106_draw_hline(disp, x0, y0, width, SH1106_INVERT);
		sh1106_flush(disp);
		sleep_ms(100);
	}
}

void demo_gfx_vline(sh1106_t *disp) {
	assert(disp);

	absolute_time_t start = get_absolute_time();
	absolute_time_t end = delayed_by_ms(start, 7000);
	srand(start);
	while (true) {
		absolute_time_t now = get_absolute_time();
		if (absolute_time_diff_us(now, end) <= 0) {
			break;
		}

		int x0 = rand() % SH1106_WIDTH;
		sleep_ms(1);
		int y0 = rand() % SH1106_HEIGHT;
		int height = rand() % 30;

		sh1106_draw_vline(disp, x0, y0, height, SH1106_INVERT);
		sh1106_flush(disp);
		sleep_ms(100);
	}
}

void demo_gfx_rect(sh1106_t *disp) {
	assert(disp);

	absolute_time_t start = get_absolute_time();
	absolute_time_t end = delayed_by_ms(start, 7000);
	srand(start);
	while (true) {
		absolute_time_t now = get_absolute_time();
		if (absolute_time_diff_us(now, end) <= 0) {
			break;
		}

		int x0 = rand() % SH1106_WIDTH;
		sleep_ms(1);
		int y0 = rand() % SH1106_HEIGHT;
		int width = rand() % 20;
		int height = rand() % 20;

		sh1106_draw_rect(disp, x0, y0, width, height, SH1106_INVERT);
		sh1106_flush(disp);
		sleep_ms(100);
	}
}

void demo_gfx_fill_rect(sh1106_t *disp) {
	assert(disp);

	absolute_time_t start = get_absolute_time();
	absolute_time_t end = delayed_by_ms(start, 7000);
	srand(start);
	while (true) {
		absolute_time_t now = get_absolute_time();
		if (absolute_time_diff_us(now, end) <= 0) {
			break;
		}

		int x0 = rand() % SH1106_WIDTH;
		sleep_ms(1);
		int y0 = rand() % SH1106_HEIGHT;
		int width = rand() % 20;
		int height = rand() % 20;

		sh1106_fill_rect(disp, x0, y0, width, height, SH1106_INVERT);
		sh1106_flush(disp);
		sleep_ms(100);
	}
}

void demo_full(sh1106_t *disp) {
	assert(disp);

	sh1106_fill_screen(disp, SH1106_BLACK);
	sh1106_flush(disp);

	log_debug("demo: core: display ON/OFF");
	demo_core_display(disp);
	sh1106_fill_screen(disp, SH1106_BLACK);
	sh1106_flush(disp);

	log_debug("demo: core: display contrast");
	demo_core_contrast(disp);
	sh1106_fill_screen(disp, SH1106_BLACK);
	sh1106_flush(disp);

	log_debug("demo: core: screen fill/clear");
	demo_core_screen(disp);
	sh1106_fill_screen(disp, SH1106_BLACK);
	sh1106_flush(disp);

	log_debug("demo: core: screen pixel");
	demo_core_pixel(disp);
	sh1106_fill_screen(disp, SH1106_BLACK);
	sh1106_flush(disp);

	log_debug("demo: gfx: line");
	demo_gfx_line(disp);
	sh1106_fill_screen(disp, SH1106_BLACK);
	sh1106_flush(disp);

	log_debug("demo: gfx: hline");
	demo_gfx_hline(disp);
	sh1106_fill_screen(disp, SH1106_BLACK);
	sh1106_flush(disp);

	log_debug("demo: gfx: vline");
	demo_gfx_vline(disp);
	sh1106_fill_screen(disp, SH1106_BLACK);
	sh1106_flush(disp);

	log_debug("demo: gfx: rect");
	demo_gfx_rect(disp);
	sh1106_fill_screen(disp, SH1106_BLACK);
	sh1106_flush(disp);

	log_debug("demo: gfx: fill rect");
	demo_gfx_fill_rect(disp);
	sh1106_fill_screen(disp, SH1106_BLACK);
	sh1106_flush(disp);
}

void demo_char(sh1106_t *disp, int x, int y, sh1106_color_t color) {
	assert(disp);

	int char_width = 8;
	int char_height = 8;

	for (int w = 0; w < char_width; w++) {
		for (int h = 0; h < char_height; h++) {
			bool is_border = (h == 0 || h == char_height - 1) || (w == 0 || w == char_width - 1);
			if (is_border) {
				sh1106_set_pixel(disp, x + w, y + h, SH1106_BLACK);
				continue;
			}
			sh1106_set_pixel(disp, x + w, y + h, color);
		}
	}
}

void demo_font(sh1106_t *disp) {
	assert(disp);

	int char_width = 8;
	int char_height = 8;

	int start_x = 10;
	int start_y = 10;

	ubyte_t c[8] = {0x18, 0x3C, 0x66, 0x7E, 0x66, 0x66, 0x66, 0x00};

	// for (int i = 0; i < sizeof(c); i++) {
	// 	sh1106_set_byte(disp, 0, i, c[i]);
	// }
	sh1106_set_byte(disp, 0, 10, 128);
	sh1106_flush(disp);

	// while (true) {
	// 	for (int y = 0; y < SH1106_HEIGHT; y += char_height) {
	// 		for (int x = 0; x < SH1106_WIDTH; x += char_width) {
	// 			demo_char(disp, x, y, SH1106_INVERT);
	// 		}
	// 	}
	// 	sh1106_flush(disp);
	// 	sleep_ms(200);
	// 	// sleep_ms(1);
	// 	// for (int y = 0; y < SH1106_HEIGHT; y += char_height) {
	// 	// 	for (int x = 0; x < SH1106_WIDTH; x += char_width) {
	// 	// 		demo_char(disp, x, y, SH1106_BLACK);
	// 	// 	}
	// 	// }
	// 	// sleep_ms(1);
	// }

	// sh1106_flush(disp);
}
