/*Write an ECP to display 'A' on LCD
using LPC2129 MC*/
#include<LPC21xx.h>
#include"delay_header.h"

#define LCD_D 0xFF<<0
#define rs 1<<8
#define e 1<<9

void LCD_INIT(void);
void LCD_CMD(unsigned char);
void LCD_DATA(unsigned char);


int main()
{
	LCD_INIT();
	
	while(1)
	{
	LCD_CMD(0x8f);
	LCD_DATA('A');
	LCD_DATA('B');
	LCD_DATA('C');
	LCD_DATA('D');
	}
	
}


/*int main()
{
	LCD_INIT();
	
	while(1)
	{	
	LCD_CMD(0x80);
	LCD_DATA('A');
	}
		
}*/

void LCD_INIT(void)
{
	IODIR0=LCD_D|rs|e;//P0.0 to P0.9 as Output pins
	LCD_CMD(0x01);//To clear the display
	LCD_CMD(0x02);//Return cursor to home position
	LCD_CMD(0x38);//8-bit interface
	LCD_CMD(0x0C);//Display ON,Cursor OFF
	LCD_CMD(0x80);//Select starting address of DDRAM
	
}

void LCD_CMD(unsigned char cmd)
{
	IOCLR0=LCD_D;//clear the data pins
	IOSET0=cmd;//Assigning command to the data pins
	IOCLR0=rs;//command register is selected
	IOSET0=e;//Latch the data to the LCD
	delay_milliseconds(2);//wait for 2 ms because
	//LCD is in internal operation mode
	IOCLR0=e;//To re-latch the next byte
	
}

void LCD_DATA(unsigned char d)
{
	IOCLR0=LCD_D;//clear the data pins
	IOSET0=d;//Assigning data to the data pins
	IOSET0=rs;//Data reigister is selected
	IOSET0=e;//latch the data to the LCD
	delay_milliseconds(2);
	IOCLR0=e;//To re-latch the next byte
	
}
