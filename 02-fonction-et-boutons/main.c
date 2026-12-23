#include <avr/io.h>
#include <util/delay.h>

int Tab[] = {0b0001 , 0b0011 , 0b0010, 0b0110, 0b0100 , 0b1100 , 0b1000 , 0b1001};
int Pas = 0;

//Portotype des fonctions
void faire_un_pas(int sens);
void DELAY_MS(int val);
//-------------------------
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

int main(void)
{
   DDRB |= (1 << DDB0) | (1 << DDB1) | (1 << DDB2) | (1 << DDB3);
   
   DDRD &= ~(1 << DDD2); 
   PORTD |=  (1 << PORTD2);

   DDRD &= ~(1 << DDD3); 
   PORTD |=  (1 << PORTD3);

   while(1)
   {
      
    if ( !(PIND & (1 << PIND2)) ) {
    faire_un_pas(1);
    }

    if(!(PIND & (1 << PIND3))){
      faire_un_pas(-1);
    }
   }

}
