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

  for (uint8_t i=0; i<2; i++) {
    delay_ms(50);
    GPIO_WriteReverse(LED_GPIO_PORT, LED_GPIO_PIN);
  };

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
  
  // How many steps/cycle we have
#define MAX_STEP   (50 * 5)
  uint16_t step = 0;
  
  while (1)
  {
    // Wait for timer to reset
    while (TIM1_GetCounter() > 1000) {};
    GPIO_WriteHigh(SERVO_GPIO_PORT, SERVO1_GPIO_PIN | SERVO2_GPIO_PIN);
    // Send servo out for 2mS
    while (1) {
      uint16_t c = TIM1_GetCounter();
      if (c >= servo1_pos) { GPIO_WriteLow(SERVO_GPIO_PORT, SERVO1_GPIO_PIN); }
      if (c >= servo2_pos) { GPIO_WriteLow(SERVO_GPIO_PORT, SERVO2_GPIO_PIN); }
      if (c >= 2000) { break; }
    }
   
    // We now have 18mS to update
    if (++step >= MAX_STEP) { step = 0; }

    uint8_t updown = (step > (MAX_STEP/2)) ? (MAX_STEP - step) : step;
    
    servo1_pos = 600 + updown * 8;
    servo2_pos = 1400 - updown * 8;
    
    if (step < 10) {
      GPIO_WriteLow(LED_GPIO_PORT, LED_GPIO_PIN);
    } else {      
      GPIO_WriteHigh(LED_GPIO_PORT, LED_GPIO_PIN);
    }
  }

}
