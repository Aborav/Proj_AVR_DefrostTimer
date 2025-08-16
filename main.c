#include <avr/io.h>
#include <avr/pgmspace.h>
#include <util/delay.h>
#include <stdio.h>
#include <avr/interrupt.h>
#include <stdbool.h>

#include "user libs/BitOperators.h"
#include "user libs/My_Millis.h"


//DEFINES
///////////////////////////////////////////
#define RED_LED_PIN PB1 ///<indication LED
#define RELAY_PIN PB2 ///<defrost relay output

#define RELAY_1() SET_BIT(PORTB,RELAY_PIN)
#define RELAY_0() CLEAR_BIT(PORTB,RELAY_PIN)
#define RED_LED_1() SET_BIT(PORTB,RED_LED_PIN)
#define RED_LED_0() CLEAR_BIT(PORTB,RELAY_PIN)

#define OPERATION_TIME 28800000 ///<normal operation 8 hours
#define DEFROST_TIME 1800000 ///<defrost operation 30 min
/* #define OPERATION_TIME 10000UL ///<normal operation 10s
#define DEFROST_TIME 6000UL ///<defrost operation 3s */
#define LED_BLINK_PERIOD 100U
///////////////////////////////////////////

//VARIABLES
///////////////////////////////////////////
uint32_t ms_counter_led;  ///<variable to compare with GetMillis
uint32_t ms_counter_oper; ///<variable to compare with GetMillis
/* uint32_t ms_counter_defrost; ///<variable to compare with GetMillis
uint32_t ms_counter_cooling; ///<variable to compare with GetMillis */
uint8_t oper_flag; ///< 0-normal, 1-defrost
uint32_t delay_time;
///////////////////////////////////////////

//FUNCTIONS
///////////////////////////////////////////
/**
 * @brief Error handler/
 * We are here in case of no response of relay/
 * Turn off LED and relay output by means of DDR reg/
 */
/* void ErrorFunction(void){
  CLEAR_BIT(PORTB,RED_LED_PIN|RELAY_PIN);
  CLEAR_BIT(DDRB,RED_LED_PIN|RELAY_PIN);
  while(1);
} */
///////////////////////////////////////////

//INTERRUPTS
///////////////////////////////////////////

///////////////////////////////////////////



//MAIN
//////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////
int main(void) 
{
  MillisInit();
  SET_BIT(DDRB,RED_LED_PIN); //led pin to output
  SET_BIT(DDRB,RELAY_PIN); //relay pin to output
  oper_flag=0; //start cooling
  delay_time=OPERATION_TIME;
  RED_LED_1();
  RELAY_0();

    while(1) 
    {
      if(oper_flag){ 
        if(MillisTick(&ms_counter_led,LED_BLINK_PERIOD)) {
          TOGGLE_BIT(PORTB,RED_LED_PIN);
        }
      }
      
      if(MillisTick(&ms_counter_oper,oper_flag?DEFROST_TIME:OPERATION_TIME)){
        oper_flag^=0x01; //oper_flag=!oper_flag;
        if(oper_flag){
        RED_LED_0();
        RELAY_1();
        } else {
        RED_LED_1();
        RELAY_0();
        }
      } 

      
    
  }
}
//////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////





