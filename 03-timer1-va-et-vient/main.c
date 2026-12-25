#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>

//Portotype des fonctions
void faire_un_pas(int sens);
void DELAY_MS(int val);
void init_timer1(void);
//-------------------------

//Variable d'etat
volatile int8_t Sens = 1;   // 1, -1 ou 0 (arrêt)
int Tab[] = {0b0001 , 0b0011 , 0b0010, 0b0110, 0b0100 , 0b1100 , 0b1000 , 0b1001};
int Pas = 0;
//------------------------------------------

void faire_un_pas(int sens){
if(sens == 1){
  Pas += 1;
  
  if(Pas == 8) Pas = 0;
  
  PORTB = Tab[Pas];
  DELAY_MS(1);
}

if(sens == -1){
  Pas -= 1;
  
  if(Pas == -1) Pas = 7;
  
  PORTB = Tab[Pas];
  DELAY_MS(1);
}
}

void DELAY_MS(int val){

int i = 0;
for(i = 0;i< val ; i++){
_delay_ms(1);
}
}

void init_timer1(void){
  TCCR1A = 0;
  TCCR1B = (1 << WGM12) | (1 << CS12) | (1 << CS10) | (1 << WGM13); // retour à 0 sur OCR1A, N = 64
  ICR1 = 15624;
  //TIMSK1 = (1 << OCIE1A);   // autorise l'interruption
  TIMSK1 = (1 << ICIE1); //Mode twelve
}

//ISR(TIMER1_COMPA_vect){
ISR(TIMER1_CAPT_vect){
  if(Sens == 1) Sens = -1;
  else Sens = 1;
}

int main(void)
{
   DDRB |= (1 << DDB0) | (1 << DDB1) | (1 << DDB2) | (1 << DDB3);
   
   DDRD &= ~(1 << DDD2); 
   PORTD |=  (1 << PORTD2);

   DDRD &= ~(1 << DDD3); 
   PORTD |=  (1 << PORTD3);

   init_timer1();
   sei();   // active les interruptions

   while(1)
   {
    faire_un_pas(Sens);
   }

}
