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
void set_servo(int16_t val1, int16_t val2);

#define SERVO_PWM_HZ          50UL
#define SERVO_TICK_HZ         1000000UL  // ~1us ticks
#define SERVO_PRESCALER       ((__CONF_FOSC / SERVO_TICK_HZ) - 1UL)
#define SERVO_TICK_HZ_ACTUAL  (__CONF_FOSC / (SERVO_PRESCALER + 1UL))
#define SERVO_PERIOD_TICKS    ((SERVO_TICK_HZ_ACTUAL / SERVO_PWM_HZ) - 1UL)

#define SERVO_RANGE           500       // +/- 0.5mS from neutral
#define SERVO_NEUTRAL_TICKS   1500      // 1.5ms

volatile uint8_t servo_step = 0;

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
  uint8_t p1_outs = INIT_P0_OUT | (enable ? INIT_P0_OUT_SERVO : 0);

  SERVO1_OUT = 0;
  SERVO2_OUT = 0;
  GPIO_P1_SetMode(p1_outs, GPIO_Mode_Output_PP);
  GPIO_P1_SetMode(p1_outs ^ 0xff, GPIO_Mode_Input_HIP);

  if (enable) {
    SERVO_nEN = 0; // power up servo right away

    PWMA_SetCounterState(HAL_State_OFF);
    PWMA_SetOverallState(HAL_State_OFF);

    PWMA_SetPrescaler((uint16_t)SERVO_PRESCALER);
    PWMA_SetPeriod((uint16_t)SERVO_PERIOD_TICKS);

    PWMA_SetEdgeAlignment(PWM_EdgeAlignment_Side);
    PWMA_SetCounterDirection(PWM_CounterDirection_Up); //down?
    PWMA_SetAutoReloadPreload(HAL_State_ON);
    PWMA_SetNonUpdateEvent(HAL_State_OFF);

#ifndef REAL_MCU_STC8H1K17T
    PWMA_PWM3_SetPort(PWMA_PWM3_AlterPort_P14_P15);
    PWMA_PWM4_SetPort(PWMA_PWM4_AlterPort_P16_P17);

    PWMA_PWM3_SetPortDirection(PWMA_PortDirOut);
    PWMA_PWM4_SetPortDirection(PWMA_PortDirOut);
    PWMA_PWM3_SetComparePreload(HAL_State_ON);
    PWMA_PWM4_SetComparePreload(HAL_State_ON);
    PWMA_PWM3_ConfigOutputMode(PWM_OutputMode_PWM_HighIfLess);
    PWMA_PWM4_ConfigOutputMode(PWM_OutputMode_PWM_HighIfLess);
    PWMA_SetPinOutputState(PWM_Pin_3 | PWM_Pin_4, HAL_State_ON);
    PWMA_PWM3_SetPortPolar(0);
    PWMA_PWM4_SetPortPolar(0);
    PWMA_PWM3_SetPortState(HAL_State_ON);
    PWMA_PWM4_SetPortState(HAL_State_ON);
#else
    // K17T: servo1 on PWM4P(P16), servo2 on PWM2N(P13)
    PWMA_PWM4_SetPort(PWMA_PWM4_AlterPort_P16_P17);
    PWMA_PWM2_SetPort(PWMA_PWM2_AlterPort_P12P54_P13);

    PWMA_PWM4_SetPortDirection(PWMA_PortDirOut);
    PWMA_PWM2_SetPortDirection(PWMA_PortDirOut);
    PWMA_PWM4_SetComparePreload(HAL_State_ON);
    PWMA_PWM2_SetComparePreload(HAL_State_ON);
    PWMA_PWM4_ConfigOutputMode(PWM_OutputMode_PWM_HighIfLess);
    PWMA_PWM2_ConfigOutputMode(PWM_OutputMode_PWM_HighIfLess);
    PWMA_SetPinOutputState(PWM_Pin_2N | PWM_Pin_4, HAL_State_ON);
    PWMA_PWM2_SetPortState(HAL_State_OFF);
    PWMA_PWM2N_SetPortPolar(0);
    PWMA_PWM2N_SetPortState(HAL_State_ON);
    PWMA_PWM4_SetPortPolar(0);
    PWMA_PWM4_SetPortState(HAL_State_ON);
#endif

    set_servo(0, 0);
    EXTI_INT_PWMA_Int_ON;
    SFRX_SET(PWMA_IER, 0); // Firmware bug: EXTI_INT_PWMA_Update_ON is implemented incorrectly
    PWMA_SetOverallState(HAL_State_ON);
    PWMA_SetCounterState(HAL_State_ON);

  } else {
    PWMA_SetCounterState(0);

#ifndef REAL_MCU_STC8H1K17T
    PWMA_PWM3_SetPortState(0);
    PWMA_PWM4_SetPortState(0);
#else
    PWMA_PWM2N_SetPortState(0);
    PWMA_PWM4_SetPortState(0);
#endif
    EXTI_INT_PWMA_Int_OFF;
    EXTI_INT_PWMA_Update_OFF;
    PWMA_SetOverallState(0);

    SERVO_nEN = 1;
  }
}

// Set servo outputs to specified values
// 0 means "center", and the rangle is from -SERVO_RANGE to SERVO_RANGE.
void set_servo(int16_t val1, int16_t val2) {
  if (val1 < -SERVO_RANGE) { val1 = -SERVO_RANGE; };
  if (val1 > SERVO_RANGE)  { val1 = SERVO_RANGE; };
  if (val2 < -SERVO_RANGE) { val2 = -SERVO_RANGE; };
  if (val2 > SERVO_RANGE)  { val2 = SERVO_RANGE; };
  uint16_t s1 = SERVO_NEUTRAL_TICKS + val1;
  uint16_t s2 = SERVO_NEUTRAL_TICKS + val2;

  // Units are timer ticks at ~1us/tick (1000..2000 => 1.0..2.0ms)
#ifndef REAL_MCU_STC8H1K17T
  PWMA_PWM3_SetCaptureCompareValue(s1);
  PWMA_PWM4_SetCaptureCompareValue(s2);
#else
  PWMA_PWM4_SetCaptureCompareValue(s1);
  PWMA_PWM2_SetCaptureCompareValue(s2);
#endif
}

INTERRUPT(PWMA_Routine, EXTI_VectPWMA) {
  servo_step = 1;
  SFRX_RESET(PWMA_SR1, 0);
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
