/*Display the Switch count on the LCD*/
#include<LPC21xx.h>
#include"lcd_header.h"
void lcd_integer(int);
#define SW 1<<14

int main()
{
int count=0;
lcd_init();
lcd_cmd(0x80);
lcd_data('A');
while(1)
{
lcd_cmd(0xC0);
if((IOPIN0&SW)==0)
{
	delay_ms(250);//To avoid switch bouncing
	count++;
	lcd_integer(count);
	while((IOPIN0&SW)==0);//wait until switch is released
	
}
}	
}

void lcd_integer(int n)
{
	unsigned char arr[5];
	signed char i=0;
	if(n==0)
	{
		lcd_data('0');
	}
	else
	{
		if(n<0)
		{
			lcd_data('-');
			n=-n;
			
		}
		while(n>0)
		{
			arr[i++]=n%10;
			n=n/10;
			
		}
		for(i=i-1;i>=0;i--)
		lcd_data(arr[i]+48);
		
	}//else	
	
}//lcd_integer
