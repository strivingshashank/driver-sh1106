#ifndef PI_PICO_SH1106_GFX_H
#define PI_PICO_SH1106_GFX_H

#include "sh1106_core.h"

/* Fill the entire screen with `color`.
 * Any unknown color is ignored.
 * Writes to buffer, use `sh1106_flush` to send to display.
 */
void sh1106_fill_screen(sh1106_t *disp, sh1106_color_t color);

/* Draws a line from `(x0, y0)` to `(x1, y1)` of `color`.
 * Out-of-bound line is clipped.
 */
void sh1106_draw_line(sh1106_t *disp, int x0, int y0, int x1, int y1, sh1106_color_t color);

/* Draws a horizontal line from `(x, y)` with `width` of `color`.
 * Out-of-bound line is clipped.
 * Negative width is ignored.
 */
void sh1106_draw_hline(sh1106_t *disp, int x, int y, int width, sh1106_color_t color);

/* Draws a vertical line from `(x, y)` with `height` of `color`.
 * Out-of-bound line is clipped.
 * Negative height is ignored.
 */
void sh1106_draw_vline(sh1106_t *disp, int x, int y, int height, sh1106_color_t color);

/* Draws an empty rectangle from `(x, y)` with `width` and `height` of `color`. */
void sh1106_draw_rect(sh1106_t *disp, int x, int y, int width, int height, sh1106_color_t color);

/* Draws an rectangle filled in `color` from `(x, y)` with `width` and `height`. */
void sh1106_fill_rect(sh1106_t *disp, int x, int y, int width, int height, sh1106_color_t color);

void sh1106_draw_bitmap(sh1106_t *disp, const uint8_t *bitmap);

#endif /* PI_PICO_SH1106_GFX_H */
