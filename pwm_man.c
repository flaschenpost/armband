// #define ONPC

#ifndef ONPC
#include "ch32fun.h"
#endif

#include <stdio.h>
#include <stdint.h>
#ifdef ONPC
#include <stdlib.h>
#endif

#define RESOLUTION 128
// Schnelle Makros für feste Pins
#define PC1_HIGH()  (GPIOC->BSHR = (1<<1))
#define PC1_LOW()   (GPIOC->BCR = (1<<1))

#define PC2_HIGH()  (GPIOC->BSHR = (1<<2))
#define PC2_LOW()   (GPIOC->BCR = (1<<2))

#define PD5_HIGH()  (GPIOD->BSHR = (1<<5))
#define PD5_LOW()   (GPIOD->BCR = (1<<5))

#define PD6_HIGH()  (GPIOD->BSHR = (1<<6))
#define PD6_LOW()   (GPIOD->BCR = (1<<6))
// PC only
#ifdef ONPC
#define PC1 1
#define PC2 2
#define PD5 5
#define PD6 6
#endif

#define PINCOUNT 4

uint8_t pins[PINCOUNT] = {PC1, PC2, PD5, PD6};
// position in dimmlist, < RESOLUTION
//volatile uint16_t dimmpos[PINCOUNT] = {5, 138, 220, 70};
volatile uint16_t dimmpos[PINCOUNT] = {RESOLUTION/2,RESOLUTION/2,RESOLUTION/2,RESOLUTION/2};
volatile uint16_t timepos[PINCOUNT] = {0};
// direction of walk in dimmlist

uint8_t timelist[RESOLUTION] = {30, 50, 50, 50, 50, 40, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 60, 50, 50, 50, 60, 50, 50, 60, 50, 50, 60, 60, 50, 60, 60, 50, 60, 60, 60, 60, 70, 60, 60, 70, 70, 60, 70, 70, 80, 70, 80, 80, 80, 80, 90, 90, 101, 101, 111, 121, 121, 151, 161, 201, 201, 161, 151, 121, 121, 111, 101, 101, 90, 90, 80, 80, 80, 80, 70, 80, 70, 70, 60, 70, 70, 60, 60, 70, 60, 60, 60, 60, 50, 60, 60, 50, 60, 60, 50, 50, 60, 50, 50, 60, 50, 50, 50, 60, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 40, 50, 50, 50, 50, 30};
uint8_t anlist[2*RESOLUTION] = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 3, 3, 3, 3, 3, 3, 3, 4, 4, 4, 4, 4, 4, 5, 5, 5, 5, 6, 6, 6, 6, 7, 7, 7, 8, 8, 8, 9, 9, 9, 10, 10, 11, 11, 12, 12, 13, 13, 14, 14, 15, 16, 16, 17, 18, 18, 19, 20, 21, 22, 23, 23, 24, 25, 27, 28, 29, 30, 31, 33, 34, 35, 37, 38, 40, 42, 43, 45, 47, 49, 51, 53, 55, 57, 60, 62, 65, 68, 70, 73, 76, 79, 83, 86, 90, 93, 97, 101, 105, 110, 114, 119, 124, 129, 134, 140, 146, 152, 164, 178, 193, 209, 227, 246, 255, 255, 246, 227, 209, 193, 178, 164, 152, 146, 140, 134, 129, 124, 119, 114, 110, 105, 101, 97, 93, 90, 86, 83, 79, 76, 73, 70, 68, 65, 62, 60, 57, 55, 53, 51, 49, 47, 45, 43, 42, 40, 38, 37, 35, 34, 33, 31, 30, 29, 28, 27, 25, 24, 23, 23, 22, 21, 20, 19, 18, 18, 17, 16, 16, 15, 14, 14, 13, 13, 12, 12, 11, 11, 10, 10, 9, 9, 9, 8, 8, 8, 7, 7, 7, 6, 6, 6, 6, 5, 5, 5, 5, 4, 4, 4, 4, 4, 4, 3, 3, 3, 3, 3, 3, 3, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };

uint32_t mult[PINCOUNT]={7,32,15,39};
uint8_t pos = 0;

typedef union {
  uint32_t raw;

  // The structured view
  struct {
    uint32_t delta :29; // Uses 29 bits
    uint32_t pin   :3;  // Uses 3 bits
  } data;
} DeltaEvent;

// sortierte Liste der Events
DeltaEvent ledSteps[PINCOUNT] = {0};
DeltaEvent changeSteps[PINCOUNT] = {0};

void addEvent(DeltaEvent q[], uint32_t delta, uint8_t pin){
  pos = 0;
  // search pos, reduce delta
  while(pos < PINCOUNT-1 && delta >= q[pos+1].data.delta){
    delta -= q[pos+1].data.delta;
    q[pos] = q[pos+1];
    pos++;
  }
  q[pos].data.delta=delta;
  q[pos].data.pin=pin;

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

#ifdef ONPC
void Delay_Ms(uint32_t l){}
void SystemInit(){}
void funGpioInitAll(){}
void funPinMode(){}
void funDigitalWrite(int a, int b){}
void __WFI(){}
#endif

void dumpEvent(uint8_t i, DeltaEvent e){
    printf("Event %d: delta %d p %d \n", i, e.data.delta, e.data.pin);
}
void dumpEvents(DeltaEvent q[], int max){
  printf("Events:\n");
  for (int i=0; i<max; i++){
    dumpEvent(i, q[i]);
  }
  printf("\n");
}
int main()
{
  // Internes System-Setup (Takt etc.)
#ifndef ONPC
  SystemInit();
  //while( !DebugPrintfBufferFree() );

  uint8_t currentDimm[PINCOUNT];
// Falls SystemInit() standardmäßig auf 48MHz geht, erzwinge hier 8MHz:
  RCC->CFGR0 &= ~(RCC_HPRE_3 | RCC_HPRE_2 | RCC_HPRE_1 | RCC_HPRE_0); // HCLK = SYSCLK / 1
  Delay_Ms(500);
  volatile uint32_t pre = SysTick->CNT;
  printf("%lu \n", pre);
  Delay_Ms(1000);
  volatile uint32_t post = SysTick->CNT;
  uint32_t diff = post;
  diff -= pre;
  printf("%lu -> %lu", post, diff);
  funGpioInitAll();
  for (uint8_t i=0; i<PINCOUNT; i++){
    funPinMode( pins[i],     GPIO_Speed_10MHz | GPIO_CNF_OUT_PP ); // Set PIN_1 to output
    currentDimm[i] = anlist[dimmpos[i]];
    uint32_t len = mult[i]*timelist[timepos[i]];
    addEvent(changeSteps, len, i); 
  }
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
  printf("Init!\n");
  printf("clock=%d\n", FUNCONF_SYSTEM_CORE_CLOCK);

#else
  for (uint8_t i=0; i<PINCOUNT; i++){
    currentDimm[i] = anlist[dimmpos[i]];
    uint32_t len = mult[i]*timelist[timepos[i]];
    addEvent(changeSteps, len, i); 
  }

  uint32_t rand_limit = 0.01*RAND_MAX;
  printf("Init!\n RAND_MAX=%d\n", RAND_MAX);
  printf("2xRESOLUTION=%d\n", 2*RESOLUTION);
#endif

  // for (uint8_t i=0; i<2*RESOLUTION; i++){
    // printf(" i %d an %d aus %d\n", i, anlist[i], auslist[i]);
  // }
  uint32_t globticks = 0;
  tick_counter=0;
  uint8_t pwm_pos=0;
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
      if(changeSteps[0].data.delta == 0){
        pin = changeSteps[0].data.pin;
        dimmpos[pin] = (dimmpos[pin]+1)%(2*RESOLUTION);
        currentDimm[pin] = anlist[dimmpos[pin]];
        timepos[pin] = (timepos[pin]+1)%RESOLUTION;
        uint32_t length = mult[pin]*timelist[timepos[pin]];
        //printf("\n");
        addEvent(changeSteps, length, pin);
        //printf("%8u c pin %d, length %lu next p %d  l %d pos %d tpos %d\n",globticks, pin, length, changeSteps[0].data.pin,changeSteps[0].data.delta, dimmpos[pin], timepos[pin]);
        // dumpEvents(changeSteps, PINCOUNT);
      } 
      continue;
      //Delay_Us(1);
      if(! tick_counter){
        //__WFI();
      }
    } 

    // */
    // how many ticks since last operation?
    while(tick_counter > 0){
      if(pwm_pos==0){
        PC1_HIGH();
        PC2_HIGH();
        PD5_HIGH();
        PD6_HIGH();
      }

      tick_counter--;
      globticks++;

      if(pwm_pos==currentDimm[0]){
        PC1_LOW();
      }
      if(pwm_pos==currentDimm[1]){
        PC2_LOW();
      }
      if(pwm_pos==currentDimm[2]){
        PD5_LOW();
      }
      if(pwm_pos==currentDimm[3]){
        PD6_LOW();
      }
      pwm_pos++;
      if(tick_counter > 50){
        printf("tc = %d glob=%d\n", tick_counter, globticks);
        tick_counter=1;
      }
      if(changeSteps[0].data.delta > 0){
        changeSteps[0].data.delta--;
      }
    }

  }
}
