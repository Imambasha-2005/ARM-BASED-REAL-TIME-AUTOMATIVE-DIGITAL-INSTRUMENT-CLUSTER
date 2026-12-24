#include<lpc21xx.h>
#include "header.h"
CAN1 v1,v2;
int c=0;
int h=0;
int i=0;

void CL_Handler(void)__irq
{
c^=1;
 if(c==1)
v1.byteA=0x10;
else
v1.byteA=0x11;

can1_tx(v1);
EXTINT=1;
VICVectAddr=0;
}

void HL_Handler(void)__irq
{
h^=1;
 if(h==1)
v1.byteA=0x12;
else
v1.byteA=0x13;

can1_tx(v1);
EXTINT=2;
VICVectAddr=0;
}

void IND_Handler(void)__irq
{
i^=1;
 if(i==1)
v1.byteA=0x14;
else
v1.byteA=0x15;

can1_tx(v1);
EXTINT=4;
VICVectAddr=0;
}

void init_ext_intr(void)
{
PINSEL0|=0xA0000000;
PINSEL1|=0x1;
EXTMODE=0x7;
EXTPOLAR=0;
VICIntSelect=0;
VICVectCntl0=14|(1<<5);
VICVectCntl1=15|(1<<5);
VICVectCntl2=16|(1<<5);
VICVectAddr0=(unsigned int)CL_Handler;
VICVectAddr1=(unsigned int)HL_Handler;
VICVectAddr2=(unsigned int)IND_Handler;
VICIntEnable=(1<<14)|(1<<15)|(1<<16);
}

int main()
{			
int temp,speed,fuel;
can1_init();
init_ext_intr();
v1.id=0x123;
v1.rtr=0;
v1.dlc=1;
v2.id=0x143;
v2.rtr=0;
v2.dlc=8;
IODIR0=1<<5;
adc_init();
	
while(1)
{
	temp=temp_read();
	speed=speed_read();
	fuel=fuel_read();
	v2.byteA=(speed<<16)|(temp&0xffff);
	v2.byteB=fuel;
	can1_tx(v2);
	delay_ms(100);
}
}
