typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;
typedef signed int s32;

extern void delay_ms(u32 ms);

typedef struct CAN1_MSG{
	u32 id;
	u32 byteA;
	u32 byteB;
	u8 rtr;
	u8 dlc;
	u8 ff;
}CAN1;
extern void can1_tx(CAN1 v);
extern void can1_init(void);

extern u32 fuel_read(void);
extern u32 speed_read(void);
extern u32 temp_read(void);
extern u32 adc_read(u8 ch_num);
extern void adc_init(void);
extern void delay_us(unsigned int us);

