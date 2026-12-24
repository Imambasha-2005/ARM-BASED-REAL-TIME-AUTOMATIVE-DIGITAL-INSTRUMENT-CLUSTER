#include <LPC21xx.H>
#include "header.h"
#define LED1 (1<<17)
#define LED2 (1<<18)
#define LED3 (1<<19)
CAN1 r1;
u8 flag,flag1;
void timer1_handler(void )  __irq //Timer interrupt
{
flag1=1;
T1IR=1;
VICVectAddr=0;
}

void timer_init()
{
T1TC=0;
T1PR=59999;
T1MR0=1000; //ms
T1MCR=3;
VICIntSelect=0;
VICVectCntl3=5|(1<<5);
VICVectAddr3=(u32)timer1_handler;
VICIntEnable=1<<5;
T1TCR=1;
}
int main(){
	float temp;
	u32 speed,fuel;
	timer_init();
	can1_init();
	config_vic_for_can1();
	uart0_init(9600);
	IODIR0|=LED1|LED2|LED3;
	IOSET0|=LED1|LED2|LED3;
	uart0_tx_string("nodeB\r\n");


	while(1){
		if(flag==1){//if msg is received by isr
			flag=0;
		if(r1.id==0x123){
			switch(r1.byteA&0xFF){  //HL CL IND interrupts
				case 0x10:	IOCLR0=LED1;
				uart0_tx_string("CL=0\r\n");
				break;
				case 0x11:	IOSET0=LED1;
				uart0_tx_string("CL=1\r\n");
				break;	
				case 0x12:	IOCLR0=LED2;
				uart0_tx_string("HL=0\r\n");break;
				case 0x13:	IOSET0=LED2;
				uart0_tx_string("HL=1\r\n");break;
				case 0x14:	IOCLR0=LED3;
				uart0_tx_string("IND=0\r\n");break;
				case 0x15:	IOSET0=LED3;
				uart0_tx_string("IND=1\r\n");break;
				
			}
		}
				if(r1.id==0x143) //sensors data
				{
					temp=(r1.byteA&0xffff);
					speed=(r1.byteA>>16);
					fuel=r1.byteB;
					
					temp=temp/30;
					speed=speed/30;
					if(flag1)
					{
					uart0_tx_string("\r\nTemperature:");
					uart0_float(temp);
					uart0_tx_string("\r\nSpeed:");
					uart0_integer((int)speed);
					uart0_tx_string("\r\nFuel:");
					uart0_integer((int)fuel);
					uart0_tx_string("%");
					flag1=0;
					}	
					
				}	
	}
	}
}
