#ifndef PI_PICO_SH1106_TEXT_H
#define PI_PICO_SH1106_TEXT_H

#include "sh1106_core.h"

void sh1106_set_cursor(sh1106_t *disp, int x, int y);

void sh1106_write_char(sh1106_t *disp, char c);

#endif /* PI_PICO_SH1106_TEXT_H */
