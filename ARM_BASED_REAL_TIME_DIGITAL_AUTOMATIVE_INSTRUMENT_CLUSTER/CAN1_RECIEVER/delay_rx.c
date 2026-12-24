#include<lpc21xx.h>
#include "header.h"

void delay_ms(u32 ms)
{
 T0PC=T0TC=0;
 T0PR=60000-1;
 T0TCR=1;
 while(T0TC<ms);
 T0TCR=0;
}
