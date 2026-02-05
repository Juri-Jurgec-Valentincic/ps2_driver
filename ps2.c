/*
 * ps2.c
 *
 * Created: 11/11/2022 11:36:29
 *  Author: juri
 */ 
#include "ps2.h"
#include "global_defines.h"
#include "ps2_scancodes.h"
#include <stdio.h>
#include <avr/io.h>
#include <avr/interrupt.h>
#include <avr/sfr_defs.h>
#include <stdbool.h>

static uint8_t buf, bit;
static bool make=true;

ISR(INT0_vect){
	if (bit == 0)
	{
		bit++;
	}
	else if (bit <=8 && bit_is_set(PINB, PORTB0))
	{
		buf |= _BV(bit-1);
		bit++;
	}
	else if (bit == 10)
	{		
		if (buf == 0xf0 || buf == 0xe0)
		{
			make=false;
		}
		else if (make) {
			int i=0;
			while (scan_codes[i][0] != buf && scan_codes[i][0])
			{	
				i++;
			}
			putchar(scan_codes[i][1]);
			//printf("%02hhx\n", buf);
		}
		else
		{
			make=true;	
		}
		bit=0;
		buf=0;
	}
	else
	{
		bit++;
	}
}

void init_ps2(void){
	// enable internal pull up
	PORTB |= _BV(PORTB0);
	// falling edge generates interupt0
	EICRA |= _BV(ISC01);
	// enable interrupt 0
	EIMSK |= _BV(INT0);
	sei();
}