#include "ch32fun.h"
#include <stdio.h>

#define RESOLUTION 64

uint8_t pins[4] = {PC1, PC2, PD5, PD6};
// position in dimmlist, max 64
uint8_t dimmpos[4] = {5, 38, 20, 10};
int8_t direct[4] = {+1, -1, -1, +1};

uint8_t auslist[RESOLUTION] = {69, 154, 55, 49, 241, 137, 35, 78, 195, 199, 111, 228, 177, 79, 127, 63, 45, 5, 139, 4, 143, 150, 57, 28, 25, 71, 163, 21, 13, 107, 61, 37, 89, 68, 49, 32, 7, 63, 33, 22, 63, 45, 13, 24, 4, 41, 3, 29, 22, 29, 21, 13, 2, 9, 16, 13, 11, 2, 4, 4, 1, 6, 3, 2};
uint8_t anlist[RESOLUTION] = {2, 5, 2, 2, 11, 7, 2, 5, 14, 16, 10, 23, 20, 10, 18, 10, 8, 1, 31, 1, 40, 47, 20, 11, 11, 35, 90, 13, 9, 83, 53, 36, 97, 83, 67, 49, 12, 121, 71, 53, 170, 136, 44, 91, 17, 195, 16, 173, 147, 217, 176, 122, 21, 106, 211, 192, 182, 37, 83, 93, 26, 175, 98, 73};
uint8_t mult[4]={12,8,5,7};
uint8_t pos = 0;

typedef struct {
    uint16_t delta; // Ticks bis zum nächsten Event
    uint8_t pintype;
} DeltaEvent;

// sortierte Liste der Events
DeltaEvent nextSteps[4] = {0};

void addEvent(uint16_t delta, uint8_t pin, uint8_t type){
  pos = 0;
  // search pos, reduce delta
  while(pos < 3 && delta >= nextSteps[pos+1].delta){
    delta -= nextSteps[pos+1].delta;
    nextSteps[pos] = nextSteps[pos+1];
    pos++;
  }
  nextSteps[pos].delta=delta;
  nextSteps[pos].pintype=pin | type<<7;

  if(pos<3){
    nextSteps[pos+1].delta -= delta;
  }
}

// sortierte Liste der Events
volatile uint8_t step = 0;
volatile uint32_t tick_counter = 0;

// Dies ist der Interrupt-Handler. Er wird alle 50µs aufgerufen.
void TIM2_IRQHandler(void) __attribute__((interrupt));
void TIM2_IRQHandler() {
  if(TIM2->INTFR & TIM_UIF)
  {
    TIM2->INTFR = ~TIM_UIF;
    tick_counter++;
  }
}

uint8_t pin;
uint8_t action;

int main()
{
    // Internes System-Setup (Takt etc.)
    SystemInit();
    funGpioInitAll();

    Delay_Ms(500);

   // Timer2 Clock aktivieren
    RCC->APB1PCENR |= RCC_APB1Periph_TIM2;
    
    // Timer2 konfigurieren
    // Bei 48 MHz Systemtakt und gewünschten 50ms (20 Hz)
    // Prescaler = 48000 - 1 (ergibt 1 kHz Zählfrequenz)
    // Period = 50 - 1 (50ms bei 1kHz)
    TIM2->PSC = 120 - 1;      // Prescaler: 48MHz / 48 = 1MHz
    TIM2->ATRLR = 30 - 1;       // Auto-reload: 50us bei 1MHz
    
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
    for (uint8_t i=0; i<4; i++){
      funPinMode( pins[i],     GPIO_Speed_10MHz | GPIO_CNF_OUT_PP ); // Set PIN_1 to output
      addEvent(i, i, 1);
    }

    printf("Init!\n");
    while(1)
    {
        // CPU in den Schlafmodus versetzen
        // Sie wacht erst beim nächsten Timer-Event auf
      //printf("woke up! %d\n", step);
      if(tick_counter > steps[steppos[0]] * mult[0]){
        tick_counter=0;
        if((dimmpos[0] >= RESOLUTION-1 && direct[0] > 0) || (dimmpos[0] <= 1 && direct[0] < 0)){
          direct[0] = - direct[0];
        }
        dimmpos[0] = (dimmpos[0]+direct[0]);
        steppos[0] = (steppos[0]+1) % 128;
      }

      if(nextSteps[0].delta > 0){
        nextSteps[0].delta--;
      }
      while(nextSteps[0].delta == 0){
        pin = nextSteps[0].pintype & 3;
        action=nextSteps[0].pintype>>7;

        funDigitalWrite(pins[pin], action);
        if(action){
          addEvent(dimm[pin], pin, 0);
        }
        else{
          addEvent(RESOLUTION - dimm[pin], pin, 1);
        }
      }
      __WFI(); 
        
    }
}
