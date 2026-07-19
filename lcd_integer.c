/*Write an ECP to display any integer 4567
on Alpha-Numeric LCD using LPC2129 MC*/
#include<LPC21xx.h>
#include"lcd_header.h"
void lcd_integer(int);

int main()
{
int number=4567;
lcd_init();
while(1)
{
lcd_cmd(0x80);
lcd_integer(-14);
lcd_cmd(0x88);
lcd_integer(0);
lcd_cmd(0xC5);
lcd_integer(number);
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
