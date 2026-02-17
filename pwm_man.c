// #define ONPC

#include "ch32fun.h"

#include <stdio.h>
#include <stdint.h>
#ifdef ONPC
#include <stdlib.h>
#endif

#define RESOLUTION 255

// PC only
#ifdef ONPC
#define PC1 1
#define PC2 2
#define PD5 5
#define PD6 6
#endif

#define PINCOUNT 4

// minimal length of a dimm change action
uint16_t BASELENGTH=70;

uint8_t pins[PINCOUNT] = {PC1, PC2, PD5, PD6};
// position in dimmlist, < RESOLUTION
volatile uint16_t dimmpos[PINCOUNT] = {5, 138, 220, 70};
// direction of walk in dimmlist
volatile int8_t dimmposDirection[PINCOUNT] = {1,1,1,1};

uint8_t auslist[RESOLUTION] = { 255, 254, 254, 254, 253, 253, 253, 253, 253, 253, 253, 253, 252, 252, 252, 252, 252, 252, 252, 252, 251, 251, 251, 251, 251, 251, 251, 251, 251, 251, 251, 251, 250, 250, 250, 250, 250, 250, 250, 250, 250, 250, 250, 249, 249, 249, 249, 249, 249, 249, 249, 248, 248, 248, 248, 248, 248, 248, 248, 247, 247, 247, 247, 247, 247, 247, 246, 246, 246, 246, 246, 246, 245, 245, 245, 245, 245, 244, 244, 244, 244, 244, 243, 243, 243, 243, 243, 242, 242, 242, 242, 241, 241, 241, 241, 240, 240, 240, 240, 239, 239, 239, 238, 238, 238, 237, 237, 237, 236, 236, 236, 235, 235, 235, 234, 234, 234, 233, 233, 232, 232, 232, 231, 231, 230, 230, 229, 229, 228, 228, 227, 227, 226, 226, 225, 225, 224, 224, 223, 223, 222, 221, 221, 220, 220, 219, 218, 218, 217, 216, 216, 215, 214, 214, 213, 212, 211, 210, 210, 209, 208, 207, 206, 205, 205, 204, 203, 202, 201, 200, 199, 198, 197, 196, 195, 194, 193, 192, 190, 189, 188, 187, 186, 184, 183, 182, 181, 179, 178, 177, 175, 174, 172, 171, 169, 168, 166, 165, 163, 161, 160, 158, 156, 155, 153, 151, 149, 147, 145, 143, 141, 139, 137, 135, 133, 131, 129, 126, 124, 122, 119, 117, 115, 112, 110, 107, 104, 102, 99, 96, 93, 90, 88, 85, 82, 78, 75, 72, 69, 66, 62, 59, 55, 52, 48, 45, 41, 37, 33, 29, 25, 21, 17, 13, 0 };
uint8_t anlist[RESOLUTION] = { 0, 1, 1, 1, 2, 2, 2, 2, 2, 2, 2, 2, 3, 3, 3, 3, 3, 3, 3, 3, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 6, 6, 6, 6, 6, 6, 6, 6, 7, 7, 7, 7, 7, 7, 7, 7, 8, 8, 8, 8, 8, 8, 8, 9, 9, 9, 9, 9, 9, 10, 10, 10, 10, 10, 11, 11, 11, 11, 11, 12, 12, 12, 12, 12, 13, 13, 13, 13, 14, 14, 14, 14, 15, 15, 15, 15, 16, 16, 16, 17, 17, 17, 18, 18, 18, 19, 19, 19, 20, 20, 20, 21, 21, 21, 22, 22, 23, 23, 23, 24, 24, 25, 25, 26, 26, 27, 27, 28, 28, 29, 29, 30, 30, 31, 31, 32, 32, 33, 34, 34, 35, 35, 36, 37, 37, 38, 39, 39, 40, 41, 41, 42, 43, 44, 45, 45, 46, 47, 48, 49, 50, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 65, 66, 67, 68, 69, 71, 72, 73, 74, 76, 77, 78, 80, 81, 83, 84, 86, 87, 89, 90, 92, 94, 95, 97, 99, 100, 102, 104, 106, 108, 110, 112, 114, 116, 118, 120, 122, 124, 126, 129, 131, 133, 136, 138, 140, 143, 145, 148, 151, 153, 156, 159, 162, 165, 167, 170, 173, 177, 180, 183, 186, 189, 193, 196, 200, 203, 207, 210, 214, 218, 222, 226, 230, 234, 238, 242, 255 };
// uint8_t auslist[RESOLUTION] = { 63, 62, 62, 62, 62, 62, 62, 61, 61, 61, 61, 61, 61, 60, 60, 60, 60, 60, 60, 59, 59, 59, 59, 59, 59, 58, 58, 58, 57, 56, 56, 55, 54, 54, 53, 52, 51, 49, 48, 47, 45, 44, 42, 40, 38, 36, 33, 32, 30, 29, 27, 26, 24, 22, 20, 19, 17, 15, 12, 10, 8, 5, 0,0 };
// uint8_t anlist[RESOLUTION] = { 0, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 2, 2, 3, 3, 3, 3, 3, 3, 4, 4, 4, 4, 4, 4, 5, 5, 5, 6, 7, 7, 8, 9, 9, 10, 11, 12, 14, 15, 16, 18, 19, 21, 23, 25, 27, 30, 31, 33, 34, 36, 37, 39, 41, 43, 44, 46, 48, 51, 53, 55, 58, 63,63 };
// uint8_t auslist[RESOLUTION] = { 255, 99, 98, 97, 96, 95, 94, 93, 92, 183, 181, 179, 177, 88, 87, 86, 85, 253, 167, 248, 82, 81, 80, 238, 157, 78, 77, 76, 151, 224, 74, 73, 145, 215, 71, 211, 139, 69, 68, 135, 67, 66, 131, 65, 64, 127, 63, 249, 185, 61, 121, 60, 237, 176, 58, 115, 57, 225, 167, 55, 109, 54, 107, 53, 105, 52, 154, 51, 151, 249, 148, 244, 145, 48, 142, 47, 232, 46, 91, 45, 89, 44, 131, 173, 214, 127, 42, 83, 41, 122, 161, 239, 79, 39, 116, 153, 227, 75, 37, 110, 109, 36, 141, 69, 203, 232, 65, 159, 187, 61, 30, 205, 201, 253, 55, 27, 185, 233, 76, 149, 73, 143, 70, 160, 112, 22, 43, 21, 103, 222, 79, 58, 19, 167, 109, 89, 122, 17, 167, 229, 16, 47, 46, 15, 103, 72, 141, 69, 27, 119, 233, 38, 62, 182, 95, 93, 91, 89, 98, 32, 73, 51, 79, 86, 37, 152, 173, 92, 89, 133, 121, 212, 106, 41, 33, 51, 117, 113, 224, 61, 91, 31, 5, 226, 218, 161, 194, 241, 4, 27, 26, 143, 86, 139, 226, 153, 247, 161, 179, 177, 5, 249, 39, 178, 61, 165, 25, 215, 107, 87, 59, 167, 13, 188, 155, 142, 83, 21, 24, 235, 203, 77, 211, 153, 35, 19, 103, 56, 127, 5, 89, 127, 17, 1, 33, 73, 65, 39, 61, 1, 63, 7, 13, 55, 7, 2, 27, 17, 5, 11, 4, 8, 5, 1, 0 };
// uint8_t anlist[RESOLUTION] = { 0, 1, 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 1, 1, 1, 1, 3, 2, 3, 1, 1, 1, 3, 2, 1, 1, 1, 2, 3, 1, 1, 2, 3, 1, 3, 2, 1, 1, 2, 1, 1, 2, 1, 1, 2, 1, 4, 3, 1, 2, 1, 4, 3, 1, 2, 1, 4, 3, 1, 2, 1, 2, 1, 2, 1, 3, 1, 3, 5, 3, 5, 3, 1, 3, 1, 5, 1, 2, 1, 2, 1, 3, 4, 5, 3, 1, 2, 1, 3, 4, 6, 2, 1, 3, 4, 6, 2, 1, 3, 3, 1, 4, 2, 6, 7, 2, 5, 6, 2, 1, 7, 7, 9, 2, 1, 7, 9, 3, 6, 3, 6, 3, 7, 5, 1, 2, 1, 5, 11, 4, 3, 1, 9, 6, 5, 7, 1, 10, 14, 1, 3, 3, 1, 7, 5, 10, 5, 2, 9, 18, 3, 5, 15, 8, 8, 8, 8, 9, 3, 7, 5, 8, 9, 4, 17, 20, 11, 11, 17, 16, 29, 15, 6, 5, 8, 19, 19, 39, 11, 17, 6, 1, 47, 47, 36, 45, 58, 1, 7, 7, 40, 25, 42, 71, 50, 84, 57, 66, 68, 2, 104, 17, 81, 29, 82, 13, 117, 61, 52, 37, 110, 9, 137, 119, 115, 71, 19, 23, 239, 215, 85, 243, 184, 44, 25, 142, 81, 193, 8, 150, 226, 32, 2, 70, 165, 157, 101, 170, 3, 206, 25, 51, 239, 34, 11, 170, 125, 44, 120, 57, 163, 176, 123, 255 };
//uint8_t auslist[RESOLUTION] = { 255, 255, 255, 255, 253, 253, 253, 253, 253, 253, 253, 253, 253, 253, 253, 253, 253, 253, 252, 252, 252, 252, 252, 252, 252, 252, 252, 252, 252, 252, 252, 252, 252, 252, 252, 252, 252, 252, 252, 252, 252, 252, 252, 252, 252, 252, 252, 251, 251, 251, 251, 251, 251, 251, 251, 251, 251, 251, 251, 251, 251, 251, 251, 251, 251, 251, 251, 251, 251, 250, 250, 250, 250, 250, 250, 250, 250, 250, 250, 250, 250, 250, 250, 250, 250, 250, 250, 249, 249, 249, 249, 249, 249, 249, 249, 249, 249, 249, 249, 249, 249, 249, 248, 248, 248, 248, 248, 248, 248, 247, 247, 247, 247, 247, 247, 246, 246, 246, 246, 246, 245, 245, 245, 245, 245, 244, 244, 244, 244, 243, 243, 243, 243, 242, 242, 242, 242, 241, 241, 241, 241, 240, 240, 240, 239, 239, 239, 238, 238, 238, 237, 237, 236, 236, 236, 235, 235, 234, 234, 234, 233, 233, 232, 232, 231, 231, 230, 230, 229, 229, 228, 228, 227, 227, 226, 225, 225, 224, 224, 223, 222, 222, 221, 220, 220, 219, 218, 217, 217, 216, 215, 214, 213, 212, 212, 211, 210, 208, 207, 206, 204, 202, 201, 199, 197, 196, 194, 192, 190, 188, 186, 184, 182, 180, 177, 175, 173, 170, 167, 165, 162, 159, 156, 153, 150, 147, 144, 140, 137, 133, 129, 126, 122, 118, 113, 109, 105, 100, 95, 91, 86, 80, 75, 70, 64, 58, 52, 46, 40, 33, 27, 20, 12, 5, 0 };
//uint8_t anlist[RESOLUTION] = { 0, 0, 0, 0, 0, 1, 1, 1, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 7, 7, 7, 7, 7, 7, 7, 8, 8, 8, 8, 8, 8, 9, 9, 9, 9, 9, 10, 10, 10, 10, 10, 11, 11, 11, 11, 12, 12, 12, 12, 13, 13, 13, 13, 14, 14, 14, 14, 15, 15, 15, 16, 16, 16, 17, 17, 17, 18, 18, 19, 19, 19, 20, 20, 21, 21, 21, 22, 22, 23, 23, 24, 24, 25, 25, 26, 26, 27, 27, 28, 28, 29, 30, 30, 31, 31, 32, 33, 33, 34, 35, 35, 36, 37, 38, 38, 39, 40, 41, 42, 43, 43, 44, 45, 47, 48, 49, 51, 53, 54, 56, 58, 59, 61, 63, 65, 67, 69, 71, 73, 75, 78, 80, 82, 85, 88, 90, 93, 96, 99, 102, 105, 108, 111, 115, 118, 122, 126, 129, 133, 137, 142, 146, 150, 155, 160, 164, 169, 175, 180, 185, 191, 197, 203, 209, 215, 222, 228, 235, 243, 250, 255 };

uint16_t mult[PINCOUNT]={7,2,5,3};
uint8_t pos = 0;

typedef union {
  // The raw 16-bit container
  uint32_t raw;

  // The structured view
  struct {
    uint32_t action :  1;  // Uses 3 bits
    uint32_t delta   : 28; // Uses 12 bits
    uint32_t pin    :  3;  // Uses 3 bits
  } data;
} DeltaEvent;

// sortierte Liste der Events
DeltaEvent ledSteps[PINCOUNT] = {0};
DeltaEvent changeSteps[PINCOUNT] = {0};

void addEvent(DeltaEvent q[], uint16_t delta, uint8_t pin, uint8_t action){
  pos = 0;
  // search pos, reduce delta
  while(pos < PINCOUNT-1 && delta >= q[pos+1].data.delta){
    delta -= q[pos+1].data.delta;
    q[pos] = q[pos+1];
    pos++;
  }
  q[pos].data.delta=delta;
  q[pos].data.pin=pin;
  q[pos].data.action=action;

  if(pos<PINCOUNT-1){
    q[pos+1].data.delta -= delta;
  }
}

// sortierte Liste der Events
volatile uint8_t step = 0;
volatile uint16_t tick_counter = 0;

#ifndef ONPC
// Dies ist der Interrupt-Handler. Er wird alle 50µs aufgerufen.
void TIM2_IRQHandler(void) __attribute__((interrupt));
void TIM2_IRQHandler() {
  if(TIM2->INTFR & TIM_UIF)
  {
    TIM2->INTFR = ~TIM_UIF;
    tick_counter++;
  }
}
#endif

uint8_t pin;
uint8_t action;

#ifdef ONPC
void Delay_Ms(uint32_t l){}
void SystemInit(){}
void funGpioInitAll(){}
void funPinMode(){}
void funDigitalWrite(int a, int b){}
void __WFI(){}
#endif


int main()
{
  // Internes System-Setup (Takt etc.)
#ifndef ONPC
  SystemInit();
  funGpioInitAll();
  //while( !DebugPrintfBufferFree() );

  Delay_Ms(500);

  // Timer2 Clock aktivieren
  RCC->APB1PCENR |= RCC_APB1Periph_TIM2;

  // Timer2 konfigurieren
  // Bei 48 MHz Systemtakt und gewünschten 50ms (20 Hz)
  // Prescaler = 48000 - 1 (ergibt 1 kHz Zählfrequenz)
  // Period = 50 - 1 (50ms bei 1kHz)
  TIM2->PSC = 48 - 1;      // Prescaler: 48MHz / 48 = 1MHz
  TIM2->ATRLR = 50 - 1;       // Auto-reload: 50us bei 1MHz

  // Update Interrupt aktivieren
  TIM2->DMAINTENR = TIM_UIE;

  // Timer starten
  TIM2->CTLR1 = TIM_CEN;

  // NVIC konfigurieren
  NVIC_EnableIRQ(TIM2_IRQn);

  /*
  // Auto-Reload-Register: Bei 48MHz Systemtakt:
  // 48 Ticks = 1µs. 50µs = 2400 Ticks.
  TIM2->ATRLR = 2400; 
  TIM2->PSC = 0;       // Kein Prescaler
  TIM2->DMAINTENR = TIM_UIE; // Update-Interrupt aktivieren
  TIM2->CTLR1 = TIM_CEN;  // Timer starten
  */
  for (uint8_t i=0; i<PINCOUNT; i++){
    funPinMode( pins[i],     GPIO_Speed_10MHz | GPIO_CNF_OUT_PP ); // Set PIN_1 to output
    addEvent(ledSteps,i, i, 1);
    uint16_t len = mult[i]*BASELENGTH;
    addEvent(changeSteps, len, i, 0); 
  }
  printf("Init!\n");
#else
  for (uint8_t i=0; i<PINCOUNT; i++){
    addEvent(ledSteps,i, i, 1);
    uint16_t len = mult[i]*BASELENGTH;
    addEvent(changeSteps, len, i, 0); 
  }

  uint32_t rand_limit = 0.01*RAND_MAX;
  printf("Init!\n RAND_MAX=%d", RAND_MAX);
#endif

  uint32_t globticks = 0;
  tick_counter=0;
  while(1)
  {
    // CPU in den Schlafmodus versetzen
    // Sie wacht erst beim nächsten Timer-Event auf
    //printf("woke up! %d\n", step);

#ifdef ONPC
    int r=rand();
    if(r < rand_limit){
      // printf("random %d\n",r);
      tick_counter++;
    }
#endif

    
    if(! tick_counter){
      Delay_Us(2);
     // __WFI();
    } 
    // */
    // how many ticks since last operation?
    while(tick_counter > 0){
      tick_counter--;
      globticks++;
      if(tick_counter > 50){
        printf("tc = %d glob=%d\n", tick_counter, globticks);
      }

      if(ledSteps[0].data.delta > 0){
        ledSteps[0].data.delta--;
      }
      uint8_t changed=0;

      while(ledSteps[0].data.delta == 0){
        pin = ledSteps[0].data.pin;
        action=ledSteps[0].data.action;
        //printf("%08ld ledstep pin %d, action %d, pos %d, aus %d, an %d\n", globticks, pin,action, dimmpos[pin],auslist[dimmpos[pin]], anlist[dimmpos[pin]]);
        //printf(".");

        if(action){
          addEvent(ledSteps, anlist[dimmpos[pin]], pin, 0);
          funDigitalWrite(pins[pin], 1);
        }
        else{
          addEvent(ledSteps, auslist[dimmpos[pin]], pin, 1);
          funDigitalWrite(pins[pin], 0);
          changed |= 1<<pin;
        }
      }

      if(changeSteps[0].data.delta > 0){
        changeSteps[0].data.delta--;
      }
      if(changed && changeSteps[0].data.delta == 0){
        pin = changeSteps[0].data.pin;
        dimmpos[pin] = (dimmpos[pin]+dimmposDirection[pin]);
        uint16_t length = mult[pin]*BASELENGTH;
        if((dimmpos[pin] >= RESOLUTION-2 && dimmposDirection[pin] > 0) || (dimmpos[pin] <= 2 && dimmposDirection[pin] < 0)){
          dimmposDirection[pin] = -dimmposDirection[pin];
          length *= 2;
          // printf("mirror %d\n", pin);
          // printf("\n%08ld changestep pin %d, pos %d length %lu\n",globticks, pin, dimmpos[pin], length);
        }
        //printf("\n%08ld changestep pin %d, pos %d length %lu\n",globticks, pin, dimmpos[pin], length);
        //printf("\n");
        addEvent(changeSteps, length, pin, 0);
        // printf("c pin %d, length %lu next p %d l %d\n",pin, length, changeSteps[0].data.pin,changeSteps[0].data.delta);
      } 
    // */
    }
  }
}
