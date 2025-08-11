#include "stm8s.h"

#define LED_GPIO_PORT  (GPIOB)
#define LED_GPIO_PIN   (GPIO_PIN_5)

#define SERVO_GPIO_PORT (GPIOC)
#define SERVO1_GPIO_PIN (GPIO_PIN_6)   // TIM1_CH1
#define SERVO2_GPIO_PIN (GPIO_PIN_7)   // TIM1_CH2

#define BUTTON_GPIO_PORT (GPIOA)
#define BUTTON_GPIO_PIN  (GPIO_PIN_2)  // Active-low output


void delay_ms (uint16_t ms) {
  for (uint16_t i=0; i<=ms; i++) {
    //for (uint8_t j=0; j<120; j++) // Nop = Fosc/4
    for (uint8_t k=0; k<10; k++)
      for (uint8_t j=0; j<120; j++) // Nop = Fosc/4
        __asm__("nop");
  }
}

static uint16_t servo1_pos = 1000;
static uint16_t servo2_pos = 1000;

#define NUM_PROGRAMS   5

// How many steps/cycle we have (each step is 20mS)
// Note only steps 0-200 should be used, 200+ is "break" (should be same as 0)
// We used t have it at 225, but we set it to 200 for no break
// (as the analog sequencer timing was not good enough to stop exactly at break)
#define MAX_STEP   200

/*
  on step duration:
  servoseq_2023b (analog) has "short" duration of 4.1-5.3 sec, "long" of 9.1-10.5 sec  (usually on shorter range)
  servoseq_2023a (digital) has durations depending on the program, but often multiple of 4.5 sec
  all STM8 chips has +/- 5% tolerance, so 1 sec delay might actuaally be 1.05 sec

  Our cycle is 230 steps, or 4.6 seconds.. of those:
  0.2 seconds (cycles -10..0) after reset is "cooldown"
  4 seconds (cycles 0..200) is main cycle
  rest      (cycles 201..MAX_STEP) is "prep"
*/

int16_t limit(int16_t val, int16_t min, int16_t max) {
  return (val < min) ? min : (val > max) ? max : val;
}

void main(void)
{

  GPIO_Init(LED_GPIO_PORT, LED_GPIO_PIN, GPIO_MODE_OUT_PP_LOW_FAST);
  GPIO_Init(SERVO_GPIO_PORT, SERVO1_GPIO_PIN | SERVO2_GPIO_PIN, GPIO_MODE_OUT_PP_LOW_SLOW);
  GPIO_Init(BUTTON_GPIO_PORT, BUTTON_GPIO_PIN, GPIO_MODE_IN_PU_NO_IT);

  // Switch to 16MHz internal oscillator
  CLK_HSICmd(ENABLE);
  while(CLK_GetFlagStatus(CLK_FLAG_HSIRDY) == FALSE);
  CLK_ClockSwitchCmd(ENABLE);
  CLK_HSIPrescalerConfig(CLK_PRESCALER_HSIDIV1);
  CLK_SYSCLKConfig(CLK_PRESCALER_CPUDIV1);
  CLK_PeripheralClockConfig(CLK_PERIPHERAL_TIMER1, ENABLE);

  // We use TIM1, with 1 count per uS, with period of 20mS
  TIM1_DeInit();
  TIM1_TimeBaseInit(16, TIM1_COUNTERMODE_UP, 20000, 0);

  /*
    TIM1_OC1Init(TIM1_OCMODE_PWM1,
    TIM1_OUTPUTSTATE_ENABLE,
    TIM1_OUTPUTNSTATE_ENABLE,
    1000,
    TIM1_OCPOLARITY_LOW,
    TIM1_OCNPOLARITY_LOW,
    TIM1_OCIDLESTATE_RESET,
    TIM1_OCNIDLESTATE_RESET);
    TIM1_CtrlPWMOutputs(ENABLE);
  */

  TIM1_Cmd(ENABLE);

  uint8_t program = FLASH_ReadByte(FLASH_DATA_START_PHYSICAL_ADDRESS + 0) % NUM_PROGRAMS;
  uint8_t altmode = (FLASH_ReadByte(FLASH_DATA_START_PHYSICAL_ADDRESS + 1) == 1) ? 1 : 0;
  uint8_t prog_down = 0;

  // do not send commands right away, to let us recover is battery is dead
  uint8_t holdoff = 10;

  uint8_t step = 0;
  uint16_t led_step = 0;

  while (1) {

    // Wait for timer to reset (happens every 20mS)
    while (TIM1_GetCounter() > 1000) {};

    // if in holdoff state, wait for a bit
    // (this is so we can start in programmer)
    if (holdoff != 0) {
      while (TIM1_GetCounter() < 2000) {};
      holdoff--;
    } else {
      // Send servo out for 2mS
      GPIO_WriteHigh(SERVO_GPIO_PORT, SERVO1_GPIO_PIN | SERVO2_GPIO_PIN);
      while (1) {
        uint16_t c = TIM1_GetCounter();
        if (c >= servo1_pos) { GPIO_WriteLow(SERVO_GPIO_PORT, SERVO1_GPIO_PIN); }
        if (c >= servo2_pos) { GPIO_WriteLow(SERVO_GPIO_PORT, SERVO2_GPIO_PIN); }
        if (c >= 2000) { break; }
      }
      // Servo send done, we now have 18mS to update
      if (++step >= MAX_STEP) { step = 0; led_step = 0; }
    }
    led_step++;

    // check program/mode switch
    if (!GPIO_ReadInputPin(BUTTON_GPIO_PORT, BUTTON_GPIO_PIN)) {
      if (prog_down < 0xF0) { prog_down++; } // button held, count time
      step = 0; // do not move if button is held
      holdoff = 10;
      led_step = 0;
    } else if (prog_down) { // button released
      step = 0;
      holdoff = 100; // wait for 2 seconds after release before switching
      led_step = 0;
      if (prog_down < 150) {
        // short press: Toggle program
        program = (program + 1) % NUM_PROGRAMS;
        FLASH_Unlock(FLASH_MEMTYPE_DATA);
        FLASH_ProgramByte(FLASH_DATA_START_PHYSICAL_ADDRESS + 0, program);
        FLASH_Lock(FLASH_MEMTYPE_DATA);
      } else {
        // long press: toggle altmode
        altmode = altmode ? 0 : 1;
        FLASH_Unlock(FLASH_MEMTYPE_DATA);
        FLASH_ProgramByte(FLASH_DATA_START_PHYSICAL_ADDRESS + 1, altmode);
        FLASH_Lock(FLASH_MEMTYPE_DATA);
      }
      prog_down = 0;
    };

    // Note: servo range is 600 to 1400 (delta 800uS), with 1000 being center
    // We calculate it from "updown", which is 0 to 100 range
    uint8_t updown = 0;
    uint8_t ignore_updown = 0;

    switch (program) {
    case 0: { // wings simulatenous
      // updown goes 0 to 100, then 100 to 0
      updown = (step > 200) ? 0 : (step > 100) ? (200 - step) : step;
    }; break;
    case 1: { // wings simulatenous, 4x speed
      if (step > 200) {
        updown = 0;
      } else {
        uint8_t substep = (step % 50);
        updown = ((substep > 25) ? (50 - substep) : substep) * 4;
      }
    }; break;
    case 2: {
      // instant step, simulteneous
      updown = ((step > 50) && (step < 150)) ? 100 : 0;
    }; break;
    case 3: {
      // instant step, simultaneous, 4x speed
      if (step > 200) {
        updown = 0;
      } else {
        uint8_t substep = (step % 50);
        updown = ((substep > 12) && (substep < 37)) ? 100 : 0;
      }
    }; break;
    case 4: {
      // "hammer": motor 1 hits 3 times, then motor 2 falls
      // hits are 0..50/50..100/100..150
      // fall is 125..175

      // updown1: 0..25 range, repeats 3 times then 0
      uint8_t substep = (step % 50);
      uint8_t ham1 = (step > 150) ? 0 : (substep > 25) ? (50 - substep): substep;
      servo1_pos = 600 + ham1 * 32;

      // updown2: 0..50 range as well, sawtooth shape
      uint8_t ham2 = (step < 125) ? 0 : (step > 190) ? 0 : (step > 175) ? 50 : (step - 125);
      servo2_pos = 600 + ham2 * 16;

      if (altmode) {
        // flip servo 2
        servo2_pos = 2000 - servo2_pos;
      }
      ignore_updown = 1;
    }; break;
    default:  // MAX_PROGRAMS or more
      updown = 0;
    }

    if (!ignore_updown) {
      if (altmode) {
        // in altmode, use half range (800 to 1200)
        servo1_pos = 800 + updown * 4;
      } else {
        // default, full range (600 to 1400)
        servo1_pos = 600 + updown * 8;
      }
      servo2_pos = 2000 - servo1_pos;
    }

    // blink LED to indicate program #.. each blink is 16 cycles (320 mS)
    // first blink is extra long if we are in altmode
    uint8_t blinkslot = (led_step >> 4);
    if (prog_down ? 0 :
        blinkslot ? (blinkslot <= (program + 1) && ((led_step & 15) < 7))
        : (altmode && (led_step > 2))) {
      GPIO_WriteLow(LED_GPIO_PORT, LED_GPIO_PIN); // LED on
    } else {
      GPIO_WriteHigh(LED_GPIO_PORT, LED_GPIO_PIN); // LED off
    }
  }

}
