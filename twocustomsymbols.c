/*Write an ECP to display two customized symbols
on Alpha-Numeric LCD using LPC2129 MC*/
#include<LPC21xx.h>
#include"lcd_header.h"
unsigned char cgram_lut[]={0x17,0x14,0x14,0x1F,0x05,
0x05,0x1D,0x00,0x0E,0X1B,0X11,0X11,0X11,0X11,0X1F,0X00};
void CGRAM_WRITE(void);

int main()
{
	lcd_init();//Initialize the LCD
	CGRAM_WRITE();//Write the lookup table bytes into CGRAM
	
  lcd_cmd(0x80);//Select the DDRAM address
	lcd_data(0);//To display custom symbol-0
	lcd_data(1);//To display custom symbol-1
	
}

void CGRAM_WRITE(void)
{
	char i;
	lcd_cmd(0x40);//select starting address of CGRAM
	
	/*Write the custom symbol bytes to CGRAM*/
	for(i=0;i<16;i++)
	lcd_data(cgram_lut[i]);
}