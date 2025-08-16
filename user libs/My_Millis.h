#ifndef _MY_Millis_H
#define _MY_Millis_H


//INCLUDES
///////////////////////////////////////////////////////////////////
#include <avr/interrupt.h>
#include <avr/io.h>
#include "BitOperators.h"
///////////////////////////////////////////////////////////////////

//DEFINES
///////////////////////////////////////////////////////////////////
#define MILLIS_USE_TIMER_0
//#define MILLIS_USE_TIMER_1 //doestn't work
///////////////////////////////////////////////////////////////////

//VERIABLES
///////////////////////////////////////////////////////////////////
volatile uint32_t ms_tick;
///////////////////////////////////////////////////////////////////

//FUNCTION PROTOTYPES
///////////////////////////////////////////////////////////////////
void MillisInit(void);
uint32_t GetMillis(void);
uint8_t MillisTick(uint32_t *counter, uint32_t delay);
///////////////////////////////////////////////////////////////////

///////////////////////////////////////////////////////////////////
/**
  * @brief ISR function for tick every 1 ms
  * No input
  * No output
  */
///////////////////////////////////////////////////////////////////
#ifdef MILLIS_USE_TIMER_0
ISR(TIMER0_COMPA_vect) {
  ms_tick++;
}
#endif
#ifdef MILLIS_USE_TIMER_1
ISR(TIMER1_COMPA_vect) {
  millis_tick++;
}
#endif

///////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////
/**
  * @brief Timer No0 init function.
  * Overflow every 1 ms.
  * Clear timer after overflow.

  */
void MillisInit(void){
/*TimerFreq=CPU_CLOCK_FREQ/Presc*(1+OCRnx)
TF=8000000/1024*(1+OCRnx)
Presc=64
OCRnx=8000/64
OCRnx=124
*/
#ifdef MILLIS_USE_TIMER_0
    CLEAR_BIT(TCCR0A,WGM00);   //CTC mode
    SET_BIT(TCCR0A,WGM01);   //CTC mode
    CLEAR_BIT(TCCR0B,WGM02);   //CTC mode

    SET_BIT(TCCR0A,COM0A1);    // Clear OC0A/OC0B on Compare Match
    CLEAR_BIT(TCCR0A,COM0A0);    //Clear OC0A/OC0B on Compare Match

    OCR0A=124;   //Frequency = 1000 (1ms)

    CLEAR_BIT(TCCR0B,CS02); //clkI/O/64 (From prescaler)
    SET_BIT(TCCR0B,CS01); //clkI/O/64 (From prescaler)
    SET_BIT(TCCR0B,CS00); //clkI/O/64 (From prescaler)

    SET_BIT(TIMSK,OCIE0A); //Timer/Counter0 Output Compare Match A Interrupt Enable
#endif
#ifdef MILLIS_USE_TIMER_1
    SET_BIT(TCCR1,CTC1); //CTC mode
    SET_BIT(TCCR1,CS12); //x64 prescaler
    SET_BIT(TCCR1,CS11); //x64 prescaler
    SET_BIT(TCCR1,CS10); //x64 prescaler
    OCR1A=124; //1000 (1ms)
    SET_BIT(TIMSK,OCIE0A);
#endif

    sei();  //set enable interrupt
}
//////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////
/**
  * @brief Return ticks from start of program
  * @return uint32_t - ticks (1ms)
  */
uint32_t GetMillis(void) {
	return (uint32_t)ms_tick;
}
//////////////////////////////////////////////////////////////////////////////////////
	
//////////////////////////////////////////////////////////////////////////////////////
/**
  * @brief this fucntion rises flag every "delay" time. 
  * To use this func: create global variable uint32_t
  * and put address in "counter" argument
  * @param[in] counter ptr to global uint32_t
  * @param[in] delay delay time
  * @return flag tick>=delay?1:0
  */
uint8_t MillisTick(uint32_t *counter, uint32_t delay) 
{
  if (ms_tick - *counter <= delay) {
    //*flag=0;
    return 0;
  } else {
    *counter = GetMillis();
    //*flag=1;
    return 1;
  }
}
//////////////////////////////////////////////////////////////////////////////////////

#endif