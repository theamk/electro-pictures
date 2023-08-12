#include "stm8s.h"

#define OUT_GPIO_PORT    (GPIOC)
#define OUT1_GPIO_PIN    (GPIO_PIN_3)
#define OUT2_GPIO_PIN    (GPIO_PIN_4)
#define OUT3_GPIO_PIN    (GPIO_PIN_5)
#define OUT4_GPIO_PIN    (GPIO_PIN_6)
#define OUTx_GPIO_PINS   (OUT1_GPIO_PIN|OUT2_GPIO_PIN|OUT3_GPIO_PIN|OUT4_GPIO_PIN)
#define OUTx_GPIO_OFFSET  3
  
#define CPU_PWR_LED_GPIO_PORT  (GPIOD)
#define CPU_PWR_GPIO_PIN   (GPIO_PIN_4)
#define CPU_LED_GPIO_PIN   (GPIO_PIN_5)

#define BUTTON_GPIO_PORT (GPIOA)
#define BUTTON_MODE_GPIO_PIN   (GPIO_PIN_2)  // Active-low output
#define BUTTON_START_GPIO_PIN  (GPIO_PIN_3)  // Active-low output


void delay_ms (uint16_t ms) {
  for (uint16_t i=0; i<=ms; i++) {
    //for (uint8_t j=0; j<120; j++) // Nop = Fosc/4
    for (uint8_t k=0; k<10; k++)
      for (uint8_t j=0; j<120; j++) // Nop = Fosc/4
        __asm__("nop"); 
  }
}

#define P(a, b, c, d) ((a) | ((b) << 1) | ((c) << 2) | ((d) << 3))
typedef struct {
  uint8_t pins; // pins to set, bitmask from P macro
  uint16_t delay_ms; // delay in milliseconds to wait
} prog_step_t;

const prog_step_t prog_steps[] = {
  // program 0
  { P(1, 0, 0, 0), 1000 },
  { P(1, 1, 0, 0), 2000 },
  { P(1, 0, 1, 0), 2000 },
  { P(1, 0, 0, 1), 2000 },
  { 0, 0 },
  // program 1
  { P(1, 0, 0, 0), 2000 },
  { P(1, 1, 0, 0), 2000 },
  { P(1, 1, 1, 0), 2000 },
  { P(1, 1, 1, 1), 2000 },
  { 0, 0 },
  // program 3
  { P(1, 0, 0, 0), 5000 },
  { P(0, 1, 0, 0), 5000 },
  { P(0, 0, 1, 0), 5000 },
  { P(0, 0, 0, 1), 5000 },
  { 0, 0 },
  // program 4
  { P(1, 1, 0, 0), 5000 },
  { P(0, 1, 1, 0), 5000 },
  { P(0, 0, 1, 1), 5000 },
  { 0, 0 },
  // end
  { 0, 0 }
};


// get a pointer to start of the program
const prog_step_t* get_program_start(uint8_t program) {
  const prog_step_t* p = prog_steps;
  uint8_t skip = program;
  while (1) {
    if (p->delay_ms == 0) { // first record is null -> we are @ EOF, invalid program number, return first as fallback
      return prog_steps;
    }
    if (skip == 0) { // found what we have!
      return p;
    }
    // skip to next block
    while (p->delay_ms != 0) { p++; }
    p++; skip--;      
  }
}



void set_pins(uint8_t val) {
  GPIO_Write(OUT_GPIO_PORT,
             (GPIO_ReadOutputData(OUT_GPIO_PORT) & ~OUTx_GPIO_PINS | (val << OUTx_GPIO_OFFSET)));
}

void set_led(uint8_t led) {
  if (led) {
    GPIO_WriteLow(CPU_PWR_LED_GPIO_PORT, CPU_LED_GPIO_PIN);
  } else {
    GPIO_WriteHigh(CPU_PWR_LED_GPIO_PORT, CPU_LED_GPIO_PIN);
  }
}

void main(void)
{

  GPIO_Init(OUT_GPIO_PORT, OUTx_GPIO_PINS, GPIO_MODE_OUT_PP_LOW_FAST);
  GPIO_Init(BUTTON_GPIO_PORT, BUTTON_MODE_GPIO_PIN|BUTTON_START_GPIO_PIN, GPIO_MODE_IN_PU_NO_IT);

  // enable "power lock" right away, turn off LED
  GPIO_Init(CPU_PWR_LED_GPIO_PORT, CPU_LED_GPIO_PIN|CPU_PWR_GPIO_PIN, GPIO_MODE_OUT_PP_HIGH_FAST);

  set_pins(0);

  // Switch to 16MHz internal oscillator
  CLK_HSICmd(ENABLE);
  while(CLK_GetFlagStatus(CLK_FLAG_HSIRDY) == FALSE);
  CLK_ClockSwitchCmd(ENABLE);  
  CLK_HSIPrescalerConfig(CLK_PRESCALER_HSIDIV1);
  CLK_SYSCLKConfig(CLK_PRESCALER_CPUDIV1); 
  
  CLK_PeripheralClockConfig(CLK_PERIPHERAL_TIMER1, ENABLE);
  TIM1_DeInit();
  // We use TIM1, with 1 count per mS, with period of 60 sec
  // TIM1_TimeBaseInit(16000, TIM1_COUNTERMODE_UP, 60000, 0);
  // We use TIM1, with 1 count per uS, with period of 10mS
  TIM1_TimeBaseInit(16, TIM1_COUNTERMODE_UP, 10000, 0);
  TIM1_Cmd(ENABLE);
  TIM1_SetCounter(1);

  enum {
    IDLE,
    MAIN_WORK,
    SETUP_PRESSED, // setup mode -- button pressed
    SETUP, // setup mode -- button released
  } mode = IDLE;

  uint16_t time_ms = 0; // program time, in milliseconds

  static uint8_t program;
  program = FLASH_ReadByte(FLASH_DATA_START_PHYSICAL_ADDRESS + 0);
  
  const prog_step_t* prog_ptr = 0; 
  uint16_t prog_next_ms = 0;

  set_led(1);
  
  while (1) {
    // wait for timer rollover
    while (!TIM1_GetFlagStatus(TIM1_FLAG_UPDATE)) {};
    TIM1_ClearFlag(TIM1_FLAG_UPDATE);
    
    time_ms+=10;
    
    // Mode button gets you into mode selection right away
    if (!GPIO_ReadInputPin(BUTTON_GPIO_PORT, BUTTON_MODE_GPIO_PIN)) {
      if (mode == SETUP) {
        // program advance
        program = (program + 1);
        if (get_program_start(program) == prog_steps) {
          program = 0;
        }
        // Record to eeprom
        FLASH_Unlock(FLASH_MEMTYPE_DATA);
        FLASH_ProgramByte(FLASH_DATA_START_PHYSICAL_ADDRESS + 0, program);
        FLASH_Lock(FLASH_MEMTYPE_DATA);
      }
      mode = SETUP_PRESSED;
      time_ms = 0; // start blinking from scratch, reset idle time
    } else if (mode == SETUP_PRESSED) {
      mode = SETUP;
    } else if ((mode == IDLE || mode == SETUP) &&
               (!GPIO_ReadInputPin(BUTTON_GPIO_PORT, BUTTON_START_GPIO_PIN))) {
      // Start program when button press is detected, exit setup if were in that mode, do not restart
      mode = MAIN_WORK;
      time_ms = 0;
      prog_ptr = get_program_start(program);
      prog_next_ms = time_ms + prog_ptr->delay_ms;
    }

    if (mode == IDLE) { // We should not really be in idle.. so if we end up there, blink fast!
      set_led((time_ms & 127) < 60);
    } else {
    // led is blinking based on program, 1-5 times, each blink 0.256 sec, repeating every 2.048 seconds
      set_led(((time_ms & 255) > 180) &&
              (((time_ms & 2047) >> 8) <= program));
    }

    if (mode == IDLE && time_ms > 3000) {
      break; // power off if idle for a while
    } else if (mode == SETUP && time_ms > 15000) {
      // eventually power off after program change. Note we reset timer every time button is down.
      break; 
    } else if (mode == MAIN_WORK) {
      if (time_ms >= prog_next_ms) {
        // Row done, do the next one
        prog_ptr++;
        if (prog_ptr->delay_ms == 0) {
          mode = IDLE; break; // go to idle, power off
        }
        // Prepare for next step.
        prog_next_ms = time_ms + prog_ptr->delay_ms;
      }
      set_pins(prog_ptr->pins);
    } // mode == MAIN_WORK
  } // main while() loop  
    
  set_pins(0);
  set_led(0);
  // Turn off main power
  GPIO_WriteLow(CPU_PWR_LED_GPIO_PORT, CPU_PWR_GPIO_PIN);

  while (1) {}; // loop forever, we should be powered down
}
