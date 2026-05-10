#include <fw_hal.h>
#include <stdio.h>
#include "gpio.h"

// Funcitons themselves are declared in gpio.c, but the INTERRUPT _have_ to be in the same file as main()
INTERRUPT(PWMA_Routine, EXTI_VectPWMA);
INTERRUPT(Int0_Routine, EXTI_VectInt0);
INTERRUPT(Int1_Routine, EXTI_VectInt1);

Settings_t settings;


static void _do_main_cycle_prog1() {
  // main cycle
  enable_ch1(1);
  enable_servo(SERVO_ON);

  uint8_t loop_count = REPEATS_TO_LOOPS(settings.repeats);

  for (uint8_t loop=0; loop<loop_count; loop++) {
    // Loop measures in centiseconds (1/100 seconds)
    for (uint8_t i=0; i<=150; i += 2) {
      // "phase" goes 0 to 50, holds at 50, then 50 to 0, then hold at 0
      uint8_t phase = (i <= 50) ? i :
          (i <= 75) ? 50 :
          (i <= 125) ? (125 - i) : 0;

      // ch1 is smooth moving, ch2 is jumps (in opposite direction)
      set_servo((int16_t)phase * 20 - 500,
                (phase > 25) ? -500 : 500);

      LED_RED = !LED_RED;
      while (!servo_step) { if (setup_hit) { return; } };
      servo_step = 0;
    }
    if (start_hit || start_down()) {
      // Keep going while button is being pressed
      loop = 0;
      start_hit = 0;
    }
  }

  enable_servo(SERVO_TIMER_ONLY);
  // Now hold CH1 only, but allow restart
  for (uint8_t loop=0; loop<loop_count; loop++) {
    for (uint8_t i=0; i<=150; i += 2) {
      LED_RED = !LED_RED;
      while (!servo_step) {
        if (setup_hit) { return; }
        if (start_hit) { return; } // not clearing start_hit, so will restart
      };
      servo_step = 0;
    }
  }

  start_hit = 0; // done, do not restart
}

void _do_setup_mode() {
  uint16_t idle_ms = 0;
  uint16_t blink_cycle_ms = 0;

  setup_hit = 0;  // clear the flag that got us here
  start_hit = 0;  // also clear start button in case it was pressed

  while (1) {
    SYS_Delay(1); // Loop runs every ~1mS
    idle_ms++;
    blink_cycle_ms++;

    // Exit on 10 seconds of no activity
    if (idle_ms >= 10000) {
      break;
    }
    // Exit if start button pressed
    if (start_hit) {
      start_hit = 0;
      break;
    }

    // LED blink pattern:
    // - Blink N times (repeats setting)
    // - Pause 1 second
    // - Repeat
    uint16_t blink_time = settings.repeats * 400;

    if (blink_cycle_ms < blink_time) {
      // In blink phase: toggle at 400ms intervals
      uint16_t blink_pos = blink_cycle_ms % 400;
      LED_RED = (blink_pos < 100) ? 1 : 0;
    } else {
      // In pause phase: LED off
      LED_RED = 0;
      if (blink_cycle_ms > (blink_time + 1000)) {
        // 1 second elapsed, start cycle again
        blink_cycle_ms = 0;
      }
    }

    // Check for setup button (increment repeats and restart cycle)
    if (setup_hit) {
      setup_hit = 0;
      idle_ms = 0;  // reset idle timer
      blink_cycle_ms = 0;  // restart blink cycle
      settings.repeats++;
      if (settings.repeats > SETTING_REPEATS_MAX) {
        settings.repeats = SETTING_REPEATS_MIN;
      }
    }
  }

  // Exit setup mode: save settings and turn off LED
  LED_RED = 0;
  eeprom_write_settings(&settings);
}

void main(void) {
  init_gpio();
  EXTI_Global_SetIntState(1);
  eeprom_read_settings(&settings);

  while(1) {
    enable_servo(SERVO_OFF);
    // Handle held-down START button
    if (start_down()) { start_hit = 1; }

    if (!(start_hit || setup_hit)) {
      // enter power down mode - this uses just 0.4uA current(!) and wakes up on any button
      PCON = 0x02;
      NOP(); NOP(); // let the interrupts fire, don't check variable right away
    }

    if (start_hit) {
      _do_main_cycle_prog1();
      enable_servo(SERVO_OFF);
      enable_ch1(0);
    }

    if (setup_hit) {
      start_hit = 0;  // Clear out any pending "start" condition
      _do_setup_mode();
      setup_hit = 0;
    }
  }
}
