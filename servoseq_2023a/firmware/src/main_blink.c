#include "stm8s.h"

#define LED_GPIO_PORT  (GPIOB)
#define LED_GPIO_PINS  (GPIO_PIN_5)	

void delay_ms (uint16_t ms) {
for (uint16_t i=0; i<=ms; i++) {
  for (uint8_t j=0; j<120; j++) // Nop = Fosc/4
    __asm__("nop"); 
 }
}

void Delay (uint16_t nCount);

void main(void)
{

  /* Initialize I/Os in Output Mode */
  GPIO_Init(LED_GPIO_PORT, LED_GPIO_PINS, GPIO_MODE_OUT_PP_LOW_FAST);

  while (1)
  {
    //GPIO_WriteReverse(LED_GPIO_PORT, (GPIO_Pin_TypeDef)LED_GPIO_PINS);
    GPIO_WriteLow(LED_GPIO_PORT, LED_GPIO_PINS);
    delay_ms(250);
    GPIO_WriteHigh(LED_GPIO_PORT, LED_GPIO_PINS);
    delay_ms(1000);
  }

}

void DelayCycle(uint16_t nCount) {
  while (nCount != 0) {
    nCount--;
  }
}
