#include <stdint.h>
#define GPIO_ENABLE_REG ((volatile uint32_t*)0x3FF44020) // 1- out 

#define GPIO_OUT_REG    ((volatile uint32_t*)0x3FF44004) // 1 - high to write
#define GPIO_IN_REG  ((volatile uint32_t*)0x3FF4403C) 
#define Push_Button 4 
#define Blue_Led 2 
void custom_delay(volatile uint32_t count) {

    while(count--) {

        __asm__ __volatile__("nop");

    }

}
void SetUp( uint8_t pin , uint8_t i ){
          i? (*GPIO_ENABLE_REG |=(1<<pin) ): (*GPIO_ENABLE_REG &= ~(1<<pin) );
  

}
uint8_t Read(uint8_t pin){
 return  ((*GPIO_IN_REG & (1<< pin))!= 0) ;
}
void Set(uint8_t pin ){

  *GPIO_OUT_REG |= (1<<pin) ;
}
void clear(uint8_t pin){
   *GPIO_OUT_REG &= ~(1<<pin) ;
}
void app_main(void){
  SetUp(Push_Button , 0 ) ;
  SetUp(Blue_Led, 1) ;
  while (1){
    if(Read(Push_Button)){
      Set(Blue_Led);
  custom_delay(20000) ;
    }
    else 
    clear(Blue_Led) ;
  }

}