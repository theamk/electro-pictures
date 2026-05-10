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
void enable_servo(uint8_t mode);
// Return if start button is held
uint8_t start_down(void);

#define SERVO_OFF         0
#define SERVO_ON          1
#define SERVO_TIMER_ONLY  2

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

// EEPROM settings management
#define SETTING_REPEATS_MIN       1
#define SETTING_REPEATS_DEFAULT   2
#define SETTING_REPEATS_MAX       4

#define REPEATS_TO_LOOPS(x)   (((x) == 4) ? 10 : ((x) == 3) ? 5 : ((x) == 2) ? 2 : 1)

typedef struct {
  uint8_t repeats;  // 1-5
  uint8_t _reserved[3];  // align to 4 bytes for future use
} Settings_t;

void eeprom_read_settings(Settings_t* settings);
void eeprom_write_settings(const Settings_t* settings);

#endif
