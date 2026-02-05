/*
 * GccApplication3.c
 *
 * Created: 11/11/2022 00:08:16
 * Author : juri
 */ 

#include "global_defines.h"
#include <stdio.h>
#include "usart.h"
#include "ps2.h"



int main(void)
{
	init_usart();
	init_stdio();
	init_ps2();
	puts("init done");
    /* Replace with your application code */
    while (1) 
    {
    }
}

