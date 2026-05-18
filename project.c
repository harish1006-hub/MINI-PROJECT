#include<lpc21XX.h>
#include"lcdstringheader.h"
#define sm_sensor 9
#define sw        8	
#define sw1        10
#define led       1<<5

void uart0_init()

{
	PINSEL0 |= 0x00000005;   
	U0LCR = 0x83;            
	U0DLL = 97;              
	U0LCR = 0x03;            
}

void uart0_tx(unsigned char data)
{
	while(!(U0LSR & (1<<5)));
	U0THR = data;
}

void uart0_str(char *s)
{
	while(*s)	
	{
	uart0_tx(*s++);

	}

}


void gsm_send_sms(char *msg)

{

	uart0_str("AT\r\n");
	delay_ms(800);
	uart0_str("AT+CMGF=1\r\n"); 
	delay_ms(800);
	uart0_str("AT+CMGS=\"+919962326686\"\r\n");
	delay_ms(800);
	uart0_str(msg);
	uart0_tx(26); 
	delay_ms(1000);
}

int main()

{
	unsigned char i=0;
	int prev_state = -1;
	lcd_init();
	IODIR0|= led;
	IOCLR0 = led;
	uart0_init();
	lcd_command(0x80);
	lcd_str("V25CE5H1");
	delay_ms(2000);
	lcd_command(0x80);
	lcd_str("HARISH M");
	delay_ms(2000);							  
	lcd_command(0x80);
	lcd_str("Automated water pump");
	for(i=0;i<20;i++)
	{
	lcd_command(0x18);
	delay_ms(300);
	}
	lcd_command(0x01);

	while(1)
	{   if(((IOPIN0>>sw)&1)==0)
         {	
		 while(((IOPIN0>>sw1)&1)==1)
		 {
		 if(prev_state != 2)
			{
			lcd_command(0x01);
			lcd_command(0x80);
			lcd_str("MANUAL MODE");
			lcd_command(0xC0);
			lcd_str("MOTOR ON");
			
				gsm_send_sms("MANUAL MODE - Motor ON \r\n");
				prev_state = 2;
			}

			lcd_command(0x80);
			lcd_str("MANUAL MODE");
			lcd_command(0xC0);
			lcd_str("MOTOR ON");
			IOSET0 = led;
			}
			
 }
 else
 {		
		if(((IOPIN0>>sm_sensor)&1)==1)
		{
			if(prev_state == 2)
			{
			lcd_command(0x01);
			lcd_command(0x80);
			lcd_str("MANUAL MODE");
			lcd_command(0xC0);
			lcd_str("MOTOR OFF");
			
				gsm_send_sms("MANUAL MODE - Motor OFF \r\n");
				prev_state = 5;
				delay_ms(1000);	
			}
			if(prev_state != 3)
			{
			lcd_command(0x01);
			lcd_command(0x80);
			lcd_str("DRY");
			lcd_command(0xC0);
			lcd_str("MOTOR ON");
			IOSET0 = led;
				gsm_send_sms("Soil is DRY - Motor ON \r\n");
				prev_state = 3;
			}
			lcd_command(0x80);
			lcd_str("DRY");
			lcd_command(0xC0);
			lcd_str("MOTOR ON");
			IOSET0 = led;
		}
		else 
		{	if(prev_state == 2)
			{
			lcd_command(0x01);
			lcd_command(0x80);
			lcd_str("MANUAL MODE");
			lcd_command(0xC0);
			lcd_str("MOTOR OFF");
			
				gsm_send_sms("MANUAL MODE - Motor OFF \r\n");
				prev_state = 5;	
				delay_ms(1000);	
			}
			if(prev_state != 4)
			{
			lcd_command(0x01);
			lcd_command(0x80);
			lcd_str("WET");
			lcd_command(0xC0);
			lcd_str("MOTOR OFF");
			IOCLR0 = led;
				gsm_send_sms("Soil is WET - Motor OFF \r\n");
				prev_state = 4;
			}
			lcd_command(0x80);
			lcd_str("WET");
			lcd_command(0xC0);
			lcd_str("MOTOR OFF");

			IOCLR0 = led;
			}
	 }
   }
}
					  