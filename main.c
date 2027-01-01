#define FAN 1<<18
#define LED3 1<<19
#define SW1 ((IOPIN0>>14)&1)
#define SW2 ((IOPIN0>>15)&1)
#define SW3 ((IOPIN0>>16)&1)
int main()
{ 
unsigned char ch;
unsigned int mode=0,count1=0,count2=0;
IODIR0=BULB|FAN|LED3;
uart0_tx_string("\r\nbluetooth mode");
uart0_tx_string("a:bulb on\r\n");
uart0_tx_string("b:bulb off\r\n");
uart0_tx_string("c:fan on\r\n");
uart0_tx_string("d:fan off\r\n");

while(1)
{
if(SW3==0)
{
while(SW3==0);
mode=!mode;
}
if(mode==0)
IOSET0=LED3;
else
IOCLR0=LED3;

if(U0LSR&1 && mode==0)
{
ch=uart0_rx();
uart0_tx(ch);
while(uart0_rx()!=13);
switch(ch)
{
case 'a':IOCLR0=BULB;break;
case 'b':IOSET0=BULB;break;
case 'c':IOCLR0=FAN;break;
case 'd':IOSET0=FAN;break;
}
}
else
{
if(SW1==0)
{
while(SW1==0);
count1++;
if(count1%2!=0)
IOCLR0=BULB;
else
IOSET0=BULB;
}

if(SW1==0)
{
while(SW1==0);
count2++;
if(count1%2!=0)
IOCLR0=FAN;
else
IOSET0=FAN;
}
}
}
} 


