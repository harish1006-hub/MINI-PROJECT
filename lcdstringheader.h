#include"delayheader.h"
#define LCD 0xf<<14
#define RS 1<<12
#define E 1<<13
void lcd_init(void);
void lcd_command(unsigned char);
void lcd_data(unsigned char);
void lcd_str(unsigned char*);          


void lcd_init()
{
	IODIR0=LCD|RS|E;
	lcd_command(0x01);
	lcd_command(0x02);
	lcd_command(0x0c);
    lcd_command(0x28);
	
}
void lcd_command(unsigned char s)
{
    IOCLR0=LCD;
	IOSET0=(s&0xf0)<<10;
	IOCLR0=RS;
    IOSET0=E;
    delay_ms(2);
    IOCLR0=E;

	IOCLR0=LCD;
	IOSET0=(s&0x0f)<<14;
	IOCLR0=RS;
    IOSET0=E;
    delay_ms(2);
    IOCLR0=E;
}
void lcd_data(unsigned char dat)
{
IOCLR0=LCD;
IOSET0=(dat&0xf0)<<10;
IOSET0=RS;
IOSET0=E;
delay_ms(2);
IOCLR0=E;

IOCLR0=LCD;
IOSET0=(dat&0x0f)<<14;
IOSET0=RS;
IOSET0=E;
delay_ms(2);
IOCLR0=E;
}
void lcd_str(unsigned char*s)
{
while(*s)
lcd_data(*s++);
}
