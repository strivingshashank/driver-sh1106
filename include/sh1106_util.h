#ifndef PI_PICO_SH1106_UTIL_H
#define PI_PICO_SH1106_UTIL_H

#include <stdint.h>
#include <stdbool.h>

#define MICRO_TO_MILLI(x) (x / 1000)
#define KILO(x) (x * 1000)
#define MEGA(x) (KILO(x) * 1000)

#define I2C_PORT i2c0
#define DISPLAY_ADDR 0x3C
#define BAUD_RATE MEGA(1)
#define SDA_PIN 4
#define SCL_PIN 5

/* Position of a pixel in buffer. */
typedef struct {
	uint8_t page;
	uint8_t byte;
	uint8_t bit;
} sh1106_display_pos_t;

/* Sets `pos` corresponding to `x` and `y`.
 * Returns true if x and y are in bound, false otherwise.
 */
bool sh1106_get_pos(int x, int y, sh1106_display_pos_t *pos);

#endif /* PI_PICO_SH1106_UTIL_H */
