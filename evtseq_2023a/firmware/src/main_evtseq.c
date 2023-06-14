#include "stm8s.h"

#define OUT_GPIO_PORT    (GPIOC)
#define OUT1_GPIO_PIN    (GPIO_PIN_3)
#define OUT2_GPIO_PIN    (GPIO_PIN_4)
#define OUT3_GPIO_PIN    (GPIO_PIN_5)
#define OUT4_GPIO_PIN    (GPIO_PIN_6)

#define CPU_PWR_GPIO_PORT  (GPIOD)
#define CPU_PWR_GPIO_PIN   (GPIO_PIN_4)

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

void main(void)
{

  GPIO_Init(OUT_GPIO_PORT, OUT1_GPIO_PIN|OUT2_GPIO_PIN|OUT3_GPIO_PIN|OUT4_GPIO_PIN,
            GPIO_MODE_OUT_PP_LOW_FAST);
  GPIO_Init(BUTTON_GPIO_PORT, BUTTON_MODE_GPIO_PIN|BUTTON_START_GPIO_PIN, GPIO_MODE_IN_PU_NO_IT);

  // enable "power lock" right away
  GPIO_Init(CPU_PWR_GPIO_PORT, CPU_PWR_GPIO_PIN, GPIO_MODE_OUT_PP_HIGH_FAST);

  // Switch to 16MHz internal oscillator
  CLK_HSICmd(ENABLE);
  while(CLK_GetFlagStatus(CLK_FLAG_HSIRDY) == FALSE);
  CLK_ClockSwitchCmd(ENABLE);  
  CLK_HSIPrescalerConfig(CLK_PRESCALER_HSIDIV1);
  CLK_SYSCLKConfig(CLK_PRESCALER_CPUDIV1);
  CLK_PeripheralClockConfig(CLK_PERIPHERAL_TIMER1, ENABLE);

  // We use TIM1, with 1 count per mS, with period of 40 sec
  TIM1_DeInit();
  TIM1_TimeBaseInit(16000, TIM1_COUNTERMODE_UP, 40000, 0);
  TIM1_Cmd(ENABLE);


  //while (TIM1_GetCounter() < 1000) {};
  delay_ms(1000);
  GPIO_WriteHigh(OUT_GPIO_PORT, OUT1_GPIO_PIN);

  //while (TIM1_GetCounter() < 3000) {};
  delay_ms(3000);
  GPIO_WriteHigh(OUT_GPIO_PORT, OUT2_GPIO_PIN);

  //while (TIM1_GetCounter() < 5000) {};
  delay_ms(3000);
  GPIO_WriteLow(OUT_GPIO_PORT, OUT2_GPIO_PIN);
  GPIO_WriteHigh(OUT_GPIO_PORT, OUT3_GPIO_PIN);

  //while (TIM1_GetCounter() < 7000) {};
  delay_ms(3000);
  GPIO_WriteLow(OUT_GPIO_PORT, OUT3_GPIO_PIN);
  GPIO_WriteHigh(OUT_GPIO_PORT, OUT4_GPIO_PIN);

  //while (TIM1_GetCounter() < 10000) {};
  delay_ms(3000);
  GPIO_WriteLow(OUT_GPIO_PORT, OUT1_GPIO_PIN);
  GPIO_WriteLow(OUT_GPIO_PORT, OUT4_GPIO_PIN);
  GPIO_WriteLow(CPU_PWR_GPIO_PORT, CPU_PWR_GPIO_PIN);

  while (1) {}; // loop forever, we should be powered down
}
