#include <fw_hal.h>
#include <stdio.h>

// "ch1" control (general purpose 2x4 power)
#define CH1_nEN     P11

#ifndef REAL_MCU_STC8H1K17T
// Regular pinout (non-T part)
// servo/"ch2" control
#define SERVO_nEN   P13
#define SERVO1_OUT  P14  // PWM3P, also P37
#define SERVO2_OUT  P16  // PWM4P
#define INIT_P0_OUT   ((1<<1)|(1<<2)|(1<<3))
#define INIT_P0_OUT_SERVO  ((1<<4)|(1<<6))

#define LED_RED     P12
#else
// Special pinout for K17T
#define SERVO_nEN   P15
#define SERVO1_OUT  P16  // PWM4P, also P37
#define SERVO2_OUT  P13  // PWM2N
#define INIT_P0_OUT   ((1<<1)|(1<<4)|(1<<5))
#define INIT_P0_OUT_SERVO  ((1<<3)|(1<<6))

#define LED_RED     P14

#endif // defined(REAL_MCU_STC8H1K17T)

#define START_BTN   P32
#define SETUP_BTN   P33

void enable_servo(uint8_t enable);

void init_gpio() {
  enable_servo(0);
  SERVO_nEN = 1;
  CH1_nEN = 1;
  LED_RED = 0;

  // Set up port 3 - pull-ups and interrups on both buttons
  GPIO_P3_SetMode((1<<2)|(1<<3), GPIO_Mode_Input_HIP);
  GPIO_SetPullUp(GPIO_Port_3, (1<<2)|(1<<3), 1);
  EXTI_Int0_SetTrigByFall;
  EXTI_Int0_SetIntState(1);
  EXTI_Int1_SetTrigByFall;
  EXTI_Int1_SetIntState(1);
}

void enable_servo(uint8_t enable) {
  uint8_t p0_outs = INIT_P0_OUT | (enable ? INIT_P0_OUT_SERVO : 0);

  SERVO1_OUT = 0;
  SERVO2_OUT = 0;
  GPIO_P1_SetMode(p0_outs, GPIO_Mode_Output_PP);
  GPIO_P1_SetMode(p0_outs ^ 0xff, GPIO_Mode_Input_HIP);
  if (enable) {
    SERVO_nEN = 0;
  } else {
    SERVO_nEN = 1;
  }
}



static volatile uint8_t setup_hit = 0;
static volatile uint8_t start_hit = 0;

INTERRUPT(Int0_Routine, EXTI_VectInt0) {
  start_hit = 1;
}

INTERRUPT(Int1_Routine, EXTI_VectInt1) {
  setup_hit = 1;
}

static void _do_main_cycle() {
  // main cycle
  CH1_nEN = 0;
  SYS_Delay(500);
  CH1_nEN = 1;
  enable_servo(1);
  SYS_Delay(500);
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
      CH1_nEN = 1;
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
