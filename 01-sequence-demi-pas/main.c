#include <avr/io.h>
#include <util/delay.h>

int main(void)
{
	DDRB |= (1 << DDB0)|(1 << DDB1)|(1<<DDB2)|(1<<DDB3);
	while(1){
		PORTB = 0b0001;
		_delay_ms(5);
		PORTB = 0b0011;
		_delay_ms(5);
		PORTB = 0b0010;
		_delay_ms(5);
		PORTB = 0b0110;
		_delay_ms(5);
		PORTB = 0b0100;
		_delay_ms(5);
		PORTB = 0b1100;
		_delay_ms(5);
		PORTB = 0b1000;
		_delay_ms(5);
		PORTB = 0b1001;
		_delay_ms(5);


}
}

