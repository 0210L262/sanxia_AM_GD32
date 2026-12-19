#include "esp8266.h"


char* ssid 		= "YOUR_WIFI_SSID";	//连接的路由器（热点）的名字，请按实际环境修改
char* password	= "YOUR_WIFI_PASSWORD";		//连接的路由器（热点）的密码，请按实际环境修改

uint8_t ESP8266_CheckOK(uint16_t wait_time)
{
	while(wait_time--)
	{
		if(uart4_length)
		{
			Delay_ms(5);
			if(uart4_length>3)
			{
				if((uart4_buffer[uart4_length-4] == 'O') && (uart4_buffer[uart4_length-3]=='K')\
					 && (uart4_buffer[uart4_length-2] == 0x0d) && (uart4_buffer[uart4_length-1]==0x0a))		
				{
					return 0;				//ok
				}
			}
			if(uart4_length>6)
			{
				if((uart4_buffer[uart4_length-7] == 'O') && (uart4_buffer[uart4_length-6]=='K')\
					 && (uart4_buffer[uart4_length-5] == 0x0d) && (uart4_buffer[uart4_length-1]==0x3e))		
				{
					return 0;				//ok
				}
			}
			if(uart4_length>3)
			{
				if((uart4_buffer[uart4_length-4] == 'O') && (uart4_buffer[uart4_length-3]=='R')\
					 && (uart4_buffer[uart4_length-2] == 0x0d) && (uart4_buffer[uart4_length-1]==0x0a))
				{
					if( (uart4_buffer[0] == 'A') && (uart4_buffer[1] == 'L') && (uart4_buffer[2] == 'R') \
						&& (uart4_buffer[3] == 'E') && (uart4_buffer[4] == 'A') && (uart4_buffer[5] == 'D') )
					{
						return 0; 			//ALREADY_OK
					}
					return 1;				//error
				}	
			}
			uart4_length = 0;			
		}
		Delay_ms(10);
	}
	return 2;							//other,overtime
}

static char edat[128]={0};
uint8_t ESP8266_SCOM(char *sdat,uint8_t mode)
{
	char st[4]={0x41,0x54,0x2B};		//AT+
	char et[3]={0x0D,0x0A};				//回车换行
	while(1)
	{
		uart4_length = 0;
		sprintf(edat,"%s%s%s",st,sdat,et);
		UART4_Send_Length((uint8_t *)edat,strlen(edat));	
		if(!ESP8266_CheckOK(1000))		//等待接收成功，break退出返回1
		{
			break;
		}
		else
		{
			if(!mode)					//失败返回0
			{
				return 0;
			}
		}
	}
	return 1;
}

static char sdat[64]={0};

void ESP8266_Software_Init(void)
{
	uint8_t connect_state = 0;
	uint8_t outmode[3] = {"+++"};
	uint8_t edat [6] = { 0x41,0x54,0x45,0x30,0x0D,0x0A };
	
	while(1)
	{	
		if(!uart4_length)							
		{
			UART4_Send_Length(outmode,3);									//退出ESP8266可能已经进入的透传模式(对其他都不影响)
			Delay_ms(100);
			UART4_Send_Length(edat,6);
			Delay_ms(100);
		}
		else
		{
			if(uart4_length>4)
			{
				Delay_ms(5);
				if((uart4_buffer[2] == 0x4f) && (uart4_buffer[3]==0x4b)\
				 && (uart4_buffer[4] == 0x0d) && (uart4_buffer[5]==0x0a))		//判断ESP8266有效格式
				{
					uart4_length = 0;
					break;
				}
				uart4_length = 0;
			}
		}
	}
	//OLED_Show_Str(0,2,"WiFi连接中",16);
	ESP8266_SCOM("CWMODE=1",1);								//作为从机（连路由器或热点）
	sprintf(sdat,"CWJAP_DEF=\"%s\",\"%s\"",ssid,password);	//合成字符
	connect_state=ESP8266_SCOM(sdat,0);
}














