#include<lpc21xx.h>
#include "header.h"
#define THRE ((U0LSR>>5)&1)
#define RDR (U0LSR & 1)

void uart0_init(unsigned int baud)
{
	unsigned int pclk,result=0;
	if(VPBDIV==0x0)
		pclk=15000000;
	else if(VPBDIV==0x01)
		pclk=60000000;
	else if(VPBDIV==0x02)
		pclk=30000000;
	
	result=15000000/(16*baud);
	PINSEL0|= 0x00000005;
	U0LCR = 0x83;
	U0DLL = result&0xff;
	U0DLM = (result>>8)&0xff;
	U0LCR=0x03;
}

void uart0_tx(unsigned char data)
{
	U0THR = data;
	while(THRE==0);
	
}

unsigned char uart0_rx()
{
	while(RDR == 0);
	return U0RBR;
}
void uart0_tx_string(char *str)
{
    while(*str)
        uart0_tx(*str++);
}
