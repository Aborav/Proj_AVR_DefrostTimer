/*   SET_BIT(DDRB,DDB1); //pin 1 to output
  SET_BIT(PORTB,PB1); //pin 1 - high
  
  we need 9600 bod, 104.17 microseconds
  TimerFreq=CPU_CLOCK_FREQ/Presc*(1+OCRnx)
  9600=8000000/x
  Presc*(1+OCRnx)=8000000/9600 (833)
  1+OCRnx=833/64 = 13-1=12
  
    CLEAR_BIT(TCCR0A,WGM00);   //CTC mode
    SET_BIT(TCCR0A,WGM01);   //CTC mode
    CLEAR_BIT(TCCR0B,WGM02);   //CTC mode

    SET_BIT(TCCR0A,COM0A1);    // Clear OC0A/OC0B on Compare Match
    CLEAR_BIT(TCCR0A,COM0A0);    //Clear OC0A/OC0B on Compare Match

    OCR0A=12;   //Frequency = 104.17 microseconds

    CLEAR_BIT(TCCR0B,CS02);     //clkI/O/64 (From prescaler)
    SET_BIT(TCCR0B,CS01|CS00);    //clkI/O/64 (From prescaler)

    sei();

    

void Delay_us(uint32_t us) { 
  us*=(F_CPU/1000000)/5;
  while(us--);
}

#define UART_TX_PIN_0() CLEAR_BIT(PORTB,PB1)
#define UART_TX_PIN_1() SET_BIT(PORTB,PB1)
#define UART_Delay() Delay_us(104)

void UART_SendByte(uint8_t data) {
  UART_TX_PIN_0();
  UART_Delay();
  for(uint8_t i=0x80;i>=0x01;i>>1){
    data&i?UART_TX_PIN_1():UART_TX_PIN_0();
    UART_Delay();
  }
  UART_TX_PIN_1();
} */