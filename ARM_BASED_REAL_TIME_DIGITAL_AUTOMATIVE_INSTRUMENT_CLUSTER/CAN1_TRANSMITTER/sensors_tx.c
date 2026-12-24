#include<lpc21xx.h>
#include "header.h"

u32 temp_read(void)
{
int temp=0,r,i;
float vout;
u32 adc_val;
adc_init();

for(i=0;i<30;i++) //temperature 30 samples
{
adc_val=adc_read(1);
vout=(adc_val*3.3)/1023;
r=vout*100;
temp=temp+r;
}
return temp;
}

u32 speed_read(void) //speed(POT) 30 samples
{
u32 adc_val;
int speed=0,r,i;
float vout;
adc_init();


for(i=0;i<30;i++)
{
adc_val=adc_read(2);
vout=(adc_val*3.3)/1023;
r=(vout/3.3)*300;
speed=speed+r;
}
return speed;
}


#define echo ((IOPIN0)>>6&1)
u32 fuel_read(void)
{
int tank_height=20,distance,fuel_height,fuel=0,time;

	IOCLR0 = 1 << 5; //trigger low
  delay_us(2);
	IOSET0=1<<5; //trigger high
delay_us(10);  //waiting to gen 8 ultra sonic pulses
IOCLR0=1<<5;  //trigger low
T0TCR = 2;  //reset the timer
T0PR = 14;  
T0PC = 0;
while(echo==0);
T0TC=0;
T0TCR = 1;  
while(echo==1); 
T0TCR=0;
time=T0TC;
distance=(time*0.0343)/2 ;
if(distance>=100)
return 0;
else
distance=100-distance;
    
return distance;
}
