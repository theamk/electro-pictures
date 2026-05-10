#include "gpio.h"
#include <fw_iap.h>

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
#else
// Special pinout for K17T
#define SERVO_nEN   P15
#define SERVO1_OUT  P16  // PWM4P, also P37
#define SERVO2_OUT  P13  // PWM2N
#define INIT_P0_OUT   ((1<<1)|(1<<4)|(1<<5))
#define INIT_P0_OUT_SERVO  ((1<<3)|(1<<6))
#endif // defined(REAL_MCU_STC8H1K17T)

#define START_BTN   P32
#define SETUP_BTN   P33

#define SERVO_TICK_HZ         1000000UL  // ~1us ticks
#define SERVO_PRESCALER       ((__CONF_FOSC / SERVO_TICK_HZ) - 1UL)
#define SERVO_TICK_HZ_ACTUAL  (__CONF_FOSC / (SERVO_PRESCALER + 1UL))
#define SERVO_PERIOD_TICKS    ((SERVO_TICK_HZ_ACTUAL / SERVO_PWM_HZ) - 1UL)

#define SERVO_NEUTRAL_TICKS   1500      // 1.5ms

volatile uint8_t servo_step = 0;
volatile uint8_t setup_hit = 0;
volatile uint8_t start_hit = 0;

INTERRUPT(Int0_Routine, EXTI_VectInt0) {
  start_hit = 1;
}

INTERRUPT(Int1_Routine, EXTI_VectInt1) {
  setup_hit = 1;
}

uint8_t start_down() {
  return (START_BTN == 0);
}

void enable_ch1(uint8_t enable) {
  CH1_nEN = enable ? 0 : 1;
}

void init_gpio(void) {
  enable_servo(SERVO_OFF);
  SERVO_nEN = 1;
  enable_ch1(0);
  LED_RED = 0;

  // Set up port 3 - pull-ups and interrups on both buttons
  GPIO_P3_SetMode((1<<2)|(1<<3), GPIO_Mode_Input_HIP);
  GPIO_SetPullUp(GPIO_Port_3, (1<<2)|(1<<3), 1);
  EXTI_Int0_SetTrigByFall;
  EXTI_Int0_SetIntState(1);
  EXTI_Int1_SetTrigByFall;
  EXTI_Int1_SetIntState(1);
}

void enable_servo(uint8_t mode) {
  uint8_t outputs_on = (mode == SERVO_ON);
  uint8_t timer_on = (mode != SERVO_OFF);
  uint8_t p1_outs = INIT_P0_OUT | (outputs_on ? INIT_P0_OUT_SERVO : 0);

  SERVO1_OUT = 0;
  SERVO2_OUT = 0;
  GPIO_P1_SetMode(p1_outs, GPIO_Mode_Output_PP);
  GPIO_P1_SetMode(p1_outs ^ 0xff, GPIO_Mode_Input_HIP);

  if (timer_on) {
    SERVO_nEN = outputs_on ? 0 : 1;

    PWMA_SetCounterState(HAL_State_OFF);
    PWMA_SetOverallState(HAL_State_OFF);

    PWMA_SetPrescaler((uint16_t)SERVO_PRESCALER);
    PWMA_SetPeriod((uint16_t)SERVO_PERIOD_TICKS);

    PWMA_SetEdgeAlignment(PWM_EdgeAlignment_Side);
    PWMA_SetCounterDirection(PWM_CounterDirection_Up);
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
    PWMA_SetPinOutputState(PWM_Pin_3 | PWM_Pin_4, outputs_on ? HAL_State_ON : HAL_State_OFF);
    PWMA_PWM3_SetPortPolar(0);
    PWMA_PWM4_SetPortPolar(0);
    PWMA_PWM3_SetPortState(outputs_on ? HAL_State_ON : HAL_State_OFF);
    PWMA_PWM4_SetPortState(outputs_on ? HAL_State_ON : HAL_State_OFF);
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
    PWMA_SetPinOutputState(PWM_Pin_2N | PWM_Pin_4, outputs_on ? HAL_State_ON : HAL_State_OFF);
    PWMA_PWM2_SetPortState(HAL_State_OFF);
    PWMA_PWM2N_SetPortPolar(0);
    PWMA_PWM2N_SetPortState(outputs_on ? HAL_State_ON : HAL_State_OFF);
    PWMA_PWM4_SetPortPolar(0);
    PWMA_PWM4_SetPortState(outputs_on ? HAL_State_ON : HAL_State_OFF);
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
// 0 means "center", and the range is from -SERVO_RANGE to SERVO_RANGE.
void set_servo(int16_t val1, int16_t val2) {
  if (val1 < -SERVO_RANGE) { val1 = -SERVO_RANGE; };
  if (val1 > SERVO_RANGE)  { val1 = SERVO_RANGE; };
  if (val2 < -SERVO_RANGE) { val2 = -SERVO_RANGE; };
  if (val2 > SERVO_RANGE)  { val2 = SERVO_RANGE; };
  uint16_t s1 = SERVO_NEUTRAL_TICKS + val1;
  uint16_t s2 = SERVO_NEUTRAL_TICKS + val2;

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

// EEPROM access functions
#define EEPROM_ADDR_SETTINGS  0x0000

void eeprom_read_settings(Settings_t* settings) {
  uint8_t* ptr = (uint8_t*)settings;
  uint16_t addr = EEPROM_ADDR_SETTINGS;

  IAP_SetWaitTime();

  for (uint8_t i = 0; i < sizeof(Settings_t); i++) {
    IAP_CmdRead(addr++);
    *ptr++ = IAP_ReadData();
  }

  // Validate: if repeats is invalid, use default
  if (settings->repeats < SETTING_REPEATS_MIN || settings->repeats > SETTING_REPEATS_MAX) {
    settings->repeats = SETTING_REPEATS_DEFAULT;
  }
}

void eeprom_write_settings(const Settings_t* settings) {
  const uint8_t* ptr = (const uint8_t*)settings;
  uint16_t addr = EEPROM_ADDR_SETTINGS;

  IAP_SetWaitTime();

  // Erase sector first (512-byte aligned)
  IAP_CmdErase(addr);

  // Write settings
  for (uint8_t i = 0; i < sizeof(Settings_t); i++) {
    IAP_WriteData(*ptr++);
    IAP_CmdWrite(addr++);
  }
}
