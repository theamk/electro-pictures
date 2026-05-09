#ifndef __GPIO_H__
#define __GPIO_H__

#include <fw_hal.h>

#ifndef REAL_MCU_STC8H1K17T
#define LED_RED     P12
#else
#define LED_RED     P14
#endif

void init_gpio(void);
void enable_ch1(uint8_t enable);
void enable_servo(uint8_t enable);

#define SERVO_RANGE           500       // +/- 0.5mS from neutral

// Set servo outputs to specified values
// 0 means "center", range is from -500 to +500 (~1.0ms..2.0ms)
void set_servo(int16_t val1, int16_t val2);

// Those are set to 1 when the corresponding button (SETUP or START) is pressed.
// They must be reset manually when handled.
extern volatile uint8_t setup_hit;
extern volatile uint8_t start_hit;

#define SERVO_PWM_HZ          50

// This is set to 1 every time servo step happens (at 50 Hz / every 20mS)
extern volatile uint8_t servo_step;

#endif
