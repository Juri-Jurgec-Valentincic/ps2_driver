/*
 * usart.c
 *
 * Created: 11/11/2022 10:24:08
 *  Author: juri
 */ 
#include "usart.h"
#include "global_defines.h"
#include <avr/io.h>
#include <avr/sfr_defs.h>
#include <stdio.h>

static int usart_putchar(char c, FILE *stream);
static FILE usart_stream = FDEV_SETUP_STREAM(usart_putchar, NULL, _FDEV_SETUP_WRITE);

void init_usart(void){
	// nastima hitrost
	UBRR0 = F_CPU/16/UART_BAUD -1;
	
	// uklop recive pa transmit, asinhrono je default, pariteta izklopjlena, 1 stop bit default, 8 data bit default
	UCSR0B = _BV(TXEN0) | _BV(RXEN0);
}

static int usart_putchar(char c, FILE *stream){
	loop_until_bit_is_set(UCSR0A, UDRE0);
	UDR0 = c;
	return 0;
}

void init_stdio(void){
	stdout = &usart_stream;
}


