#include <fw_hal.h>
#include <stdio.h>
#include "gpio.h"

// Funcitons themselves are declared in gpio.c, but the INTERRUPT _have_ to be in the same file as main()
INTERRUPT(PWMA_Routine, EXTI_VectPWMA);
INTERRUPT(Int0_Routine, EXTI_VectInt0);
INTERRUPT(Int1_Routine, EXTI_VectInt1);


static void _do_main_cycle() {
  // main cycle
  enable_ch1(1);
  enable_servo(1);

  for (uint8_t i=0; i<=50; i++) {
    set_servo((int16_t)i * 10 - 500, (int16_t)i * 20 - 500);
    LED_RED = !LED_RED;
    while (!servo_step) {};
    servo_step = 0;
    if (setup_hit) { return; };
  }
  for (uint8_t i=0; i<50; i++) {
    set_servo((int16_t)i * 10, 500 - (int16_t)i * 20);
    LED_RED = !LED_RED;
    while (!servo_step) {};
    servo_step = 0;
    if (setup_hit) { return; };
  }
}


void main(void) {
  uint8_t cycle = 0;
  init_gpio();
  EXTI_Global_SetIntState(1);

  while(1) {
    enable_servo(0);
    PCON = 0x02; // enter power down mode - set PD
    // this give 0.4uA current(!!!) and wakes up with "int1"
    NOP(); NOP(); // let the interrupts work

    if (start_hit) {
      _do_main_cycle();
      enable_servo(0);
      enable_ch1(0);
      start_hit = 0;
    }

    if (setup_hit) {
      for (uint8_t i=0; i<10; i++) {
        LED_RED = 1;
        SYS_Delay(100);
        LED_RED = 0;
        SYS_Delay(100);
      }
      setup_hit = 0;
      start_hit = 0;
    }
  }
}
