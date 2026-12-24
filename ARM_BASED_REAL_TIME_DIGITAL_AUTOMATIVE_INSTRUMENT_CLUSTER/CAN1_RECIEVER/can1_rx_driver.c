#include <LPC21xx.H>
#include "header.h"
#define RBS (C1GSR&1)

void can1_init(void){
	PINSEL1|=0x40000;//P0.25->CAN1 RX
	VPBDIV=1;//*PCLK=60MHz
	C1MOD=1;//reset mode
	AFMR=2;//
	C1BTR=0x001C001D;//Baud is 125Kbps
	C1MOD=0;//cancel reset mode	
}


void can1_rx(CAN1 *ptr){
	while(RBS==0);
	ptr->id=C1RID;//get id
	ptr->dlc=(C1RFS>>16)&0xF;//extract dlc
	ptr->rtr=(C1RFS>>30)&1;//extract rtr
	if(ptr->rtr==0){//if data-frame
		ptr->byteA=C1RDA;//get lower 4bytes data
		ptr->byteB=C1RDB;//get higher 4bytes data
	}
	
	C1CMR=(1<<2);//Release receiver buffer
}


extern CAN1 r1;
extern u8 flag;

void can1_rx_handler(void) __irq{
	r1.id=C1RID;
	r1.dlc=(C1RFS>>16)&0xF;
	r1.rtr=(C1RFS>>30)&1;
	if(r1.rtr==0){
		r1.byteA=C1RDA;
		r1.byteB=C1RDB;
	}
	C1CMR=(1<<2);//*
	flag=1;//further used in main func
	VICVectAddr=0;
}

void config_vic_for_can1(void){
	VICIntSelect=0;
	VICVectCntl2=26|(1<<5);
	VICVectAddr2=(u32)can1_rx_handler;
	
	VICIntEnable=(1<<26);
	C1IER=1;//En CAN1 Rx Intr
}


