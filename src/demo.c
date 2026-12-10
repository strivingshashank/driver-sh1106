#include "demo.h"
#include "log.h"
#include "sh1106_core.h"
#include "sh1106_gfx.h"
#include "sh1106_text.h"

#include <assert.h>
#include <pico/time.h>
#include <pico/types.h>
#include <stdlib.h>
#include <string.h>

#define DELAY_MS 500

#define LOGO_THE_INDIAN_PUBLIC_SCHOOL_UPSCAYL_4X_UPSCAYL_STANDARD_4X_HEIGHT 60
#define LOGO_THE_INDIAN_PUBLIC_SCHOOL_UPSCAYL_4X_UPSCAYL_STANDARD_4X_WIDTH 30

// array size is 224
static const uint8_t ips_logo[] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x1e, 0x00, 0x00, 0x00, 0x78, 0x00, 0x00, 0x07, 0x2c, 0x00, 0x00, 0x18, 0xb0, 0x00,
    0x00, 0x40, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x06, 0x00, 0x00, 0x60, 0x18, 0x00, 0x00, 0x80, 0x60, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x20, 0x80, 0x00, 0xff, 0xff, 0xfc, 0x03,
    0xff, 0xff, 0xf0, 0x0f, 0xff, 0xff, 0xc0, 0x3f, 0xff, 0xff, 0x00, 0xff, 0xff, 0xfc, 0x03, 0xff, 0xff, 0xf0, 0x0f,
    0xff, 0xff, 0xc0, 0x3e, 0xff, 0xff, 0x00, 0xfb, 0xed, 0xfc, 0x03, 0xf7, 0xff, 0xf0, 0x0f, 0xff, 0xff, 0xc0, 0x3f,
    0xff, 0xff, 0x00, 0xff, 0xff, 0xfc, 0x03, 0xff, 0xff, 0xf0, 0x0f, 0xff, 0xff, 0xc0, 0x3f, 0xff, 0xff, 0x00, 0xff,
    0xff, 0xfc, 0x03, 0xff, 0xff, 0xf0, 0x0f, 0xff, 0xff, 0xc0, 0x3f, 0xff, 0xff, 0x00, 0xff, 0xff, 0xfc, 0x03, 0xff,
    0xff, 0xf0, 0x0f, 0xff, 0xff, 0xc0, 0x3f, 0xff, 0xff, 0x00, 0xfd, 0xce, 0xfc, 0x01, 0xfe, 0x0f, 0xf0, 0x07, 0xf0,
    0x3f, 0x80, 0x0f, 0xc0, 0xfe, 0x00, 0x3f, 0x03, 0xf0, 0x00, 0x7c, 0x0f, 0xc0, 0x01, 0xf0, 0x3e, 0x00, 0x03, 0xc0,
    0xf0, 0x0f, 0x07, 0x07, 0x83, 0xfc, 0x0e, 0x1c, 0x0f, 0x70, 0x1c, 0x60, 0x39, 0xc0, 0x3f, 0x00, 0xff, 0xff, 0xfb,
    0xff, 0xff, 0xfe, 0xcf, 0xff, 0xff, 0xf8, 0x3f, 0xff, 0xff, 0xe0, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
    0xff, 0x00, 0xff, 0xfc, 0x00, 0x03, 0xbf, 0xf0, 0x00, 0x0f, 0xff, 0xc0, 0x00, 0x3f, 0xff};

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

	sh1106_set_cursor(disp, 8, 4);
	sh1106_write_char(disp, 'X');
	sh1106_write_char(disp, 'Y');
	sh1106_write_char(disp, 'Z');

	// while (true) {
	// 	char c = ' ';
	// 	for (uint8_t y = 0; y < 8; y++) {
	// 		for (uint8_t x = 0; x < 16; x++) {
	// 			if ('~' <= c) {
	// 				goto CLEAR;
	// 			}

	// 			log_debug("(x, y):(%d, %d) -> %c", x, y, c);
	// 			sh1106_write_char(disp, c);
	// 			c++;
	// 			sleep_ms(20);
	// 		}
	// 	}

	// CLEAR:
	// 	sh1106_flush(disp);
	// 	sleep_ms(200);
	// 	sh1106_fill_screen(disp, SH1106_BLACK);
	// 	sh1106_flush(disp);
	// 	// sleep_ms(200);
	// }
}

void demo_img(sh1106_t *disp) {
	assert(disp);

	for (uint8_t p = 0; p < 8; p++) {
		for (uint8_t b = 0; b < 128; b++) {
			uint8_t i = p * 128 + b;
			if (224 <= i) {
				return;
			}
			disp->buffer[p][b] = ips_logo[i];
		}
	}

	// memcpy(disp->buffer, ips_logo, sizeof(ips_logo));
}

void demo_set_byte(sh1106_t *disp) {
	assert(disp);

	uint8_t data[200] = {0};
	for (int i = 0; i < 200; i++) {
		data[i] = i;
	}

	sh1106_set_bytes(disp,4,2, data, sizeof(data));
}
