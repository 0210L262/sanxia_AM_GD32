#include "mqtt_handle.h"
#include "HX711.h"

MQTT_Parameter  BDTG_Device;

#define BUFMAX  400
uint8_t mqtt_buf[600] = {0};
uint8_t mqtt_data[600] = {0};  //用于存储数据
uint8_t esp8266_state = 0;
uint16_t data[5];

char* mqtt_server 				=	"mqtt.example.com";	//服务器设备型的地址，请按实际环境修改
char* mqtt_server_port			= 	"1883";			//服务器对应端口号
char* platform_client_id 		= 	"YOUR_MQTT_CLIENT_ID";                         //客户端ID，请按实际环境修改
char* platform_user_name 		= 	"YOUR_MQTT_USERNAME";                                        //MQTT账号名称，请按实际环境修改
char* platform_password 		= 	"YOUR_MQTT_PASSWORD";      //MQTT账号密码，请按实际环境修改
char* platform_topic_SubName	= 	"device/YOUR_DEVICE_ID/down";         //订阅主题，请按实际环境修改
char* platform_topic_PusName 	= 	"device/YOUR_DEVICE_ID/up";  //发布主题，请按实际环境修改



char json_string[0x300]	=	{0};									//提取出的json格式字符串
uint8_t mqtt_publish_state = 0;
uint8_t mqtt_connect_state = 0;
static char idat[128]={0};

void MQTT_Software_Init(void)										//软件初始化
{					
	MQTT_Parameter_Init();
	sprintf(idat,"CIPSTART=\"TCP\",\"%s\",%s",mqtt_server,mqtt_server_port);	
	ESP8266_SCOM(idat,1);											//连接网站
	ESP8266_SCOM("CIPMODE=1",1);									//设置透传模式
	ESP8266_SCOM("CIPSEND",1);										//进入透传模式
	MQTT_Connect();													//连接服务器
	MQTT_Subscribe();												//订阅频道
}

uint8_t MQTT_Date_Conversion(void)									//将订阅接收数组中的数据提取入json_string[]数组,失败返回0,成功返回1
{
	uint16_t k_length = uart4_length, c_length = 0, rk_state = 0 , rk_length = 0,s_length = 0;
	
	for(c_length = 0; c_length < k_length; c_length++)
	{
		if(uart4_buffer[c_length]=='{')
		{
			rk_state = 1;
			rk_length++;
		}
		else if(uart4_buffer[c_length]=='}')
		{
			rk_length--;
		}
		if(rk_state)
		{
			if(rk_length)											//{}内有效数据
			{
				json_string[s_length++]=uart4_buffer[c_length];
			}
			else
			{
				json_string[s_length++] = '}';
				json_string[s_length++] = '\0';
				rk_state = 2;
				break;
			}
		}
	}
	if(rk_state == 2)												//完成转换
	{
		return 1;
	}
	return 0;														//转换失败
}

/*
功能：MQTT参数初始化
参数：device 代初始化的设备
*/
void MQTT_Parameter_Init(void)
{	
	MQTT_Parameter *mqtt_device;	

	mqtt_device = &BDTG_Device;
	mqtt_device->client_id = (char *)platform_client_id;
	mqtt_device->user_name = (char *)platform_user_name;
	mqtt_device->password = (char *)platform_password;	
	mqtt_device->topic_SubName = (char *)platform_topic_SubName;
	mqtt_device->topic_PusName = (char *)platform_topic_PusName;
}


/*
功能：MQTT数据发送
参数：*str 数据   len  长度
说明：封装串口发送函数
*/
void MQTT_testTem_Send(uint8_t *str, uint16_t len)
{
    UART4_Send_Length(str,len);	
}


/*
功能：检查MQTT数据反馈标志
说明：通过串口消息队列中断数据判断
*/
uint8_t MQTT_Check_Ack(uint8_t mode_ack)
{
	uint8_t ack_flag = 0;	
	if(uart4_length)
	{
		Delay_ms(10);
		switch(mode_ack)      //选择反馈数据类型
		{
			case CONNACK:
				if(uart4_buffer[1] == 0x02 || uart4_buffer[2] == 0x00 || uart4_buffer[3] == 0x00) //0x00 表示连接成功
				{
				   ack_flag = CONNACK;	
				}
			break;
			case PUBACK: 
				ack_flag = PUBACK; 					   
			break;
			case SUBACK:
				if(uart4_buffer[1] == 0x03 || uart4_buffer[2] == 0x00 || uart4_buffer[3] == 0x01) //0x01 表示订阅成功
				{
					ack_flag = SUBACK;
				}	
			break;
			case UNSUBACK:

			break;
			default:
			break;
		}			
	}
	return ack_flag;
}


/*
功能：连接服务器
参数：device 待连接的设备
*/
char connect_buf[450];
uint16_t connect_len = 0;
uint8_t MQTT_Connect(void)
{ 
	uint8_t wait_time = 5;
	MQTTPacket_connectData data = MQTTPacket_connectData_initializer;	
	MQTT_Parameter *mqtt_parameter;     //MQTT参数指针
	int buflen = sizeof(connect_buf);
	
	MQTT_Parameter_Init();	
	mqtt_parameter = &BDTG_Device;
	data.clientID.cstring = mqtt_parameter->client_id;	//客户端标识符 ID payload
	data.keepAliveInterval = 60;					  	//keep Alive 单位s
	data.cleansession = 1;							  	//清理会话标志置位
	data.username.cstring = mqtt_parameter->user_name;	//用户名
	data.password.cstring = mqtt_parameter->password;	//用户密码
	data.MQTTVersion = 4;
	connect_len = MQTTSerialize_connect((uint8_t *)connect_buf, buflen, &data);

	do{
		uart4_length = 0;
		UART4_Send_Length((uint8_t *)connect_buf, connect_len);   //MQTT数据发送 	
		Delay_ms(3000);
		wait_time--;	
		if(!wait_time)
		{	
			return 1;		//超时退出
		}
	}while(MQTT_Check_Ack(CONNACK) != CONNACK); 
	return 0;
}



/*
功能：消息订阅
参数：*topic   订阅的主题
返回值：0订阅成功  1订阅失败
*/
unsigned char sub_buf[300];
uint8_t MQTT_Subscribe(void)
{
	uint8_t wait_time = 10;
	int buflen = sizeof(sub_buf);
	int msgid = 1;
	int req_qos = 0;
	uint16_t len;
	MQTTString topicString = MQTTString_initializer;
	MQTT_Parameter *mqtt_parameter;   //MQTT参数指针
	
	MQTT_Parameter_Init();
	mqtt_parameter = &BDTG_Device;
	topicString.cstring = mqtt_parameter->topic_SubName;
	len = MQTTSerialize_subscribe(sub_buf, buflen, 0, msgid, 1, &topicString, &req_qos);
	
	do{
		uart4_length = 0;
		MQTT_testTem_Send((uint8_t *)sub_buf, len);   //MQTT数据发送	
		Delay_ms(1000);
		wait_time--;	
		if(!wait_time)
		{	
			return 1;		//超时退出
		}		
	}while(MQTT_Check_Ack(SUBACK) != SUBACK);
	
	return 0;
}



/*
功能：消息发布
参数：*topic 发布的主题
       *str  发布的内容
返回值：0发布失败 1发布成功
*/
unsigned char buf[0x300];
uint8_t MQTT_Publish(char *str)
{
	int buflen = sizeof(buf);
	uint16_t payloadlen,len;
	uint8_t *payload = (uint8_t *)str;
	MQTTString topicString = MQTTString_initializer;
	payloadlen = strlen(str);	
    MQTT_Parameter *mqtt_parameter;   //MQTT参数指针

	mqtt_parameter = &BDTG_Device;
		
	topicString.cstring = mqtt_parameter->topic_PusName; 
	
	len = MQTTSerialize_publish(buf, buflen, 0, 0, 0, 0, topicString, (uint8_t *)payload, payloadlen);
	
	MQTT_testTem_Send(buf, len);
	
	return 1;
}


/*
功能：以字节类型上传数据到OneNET (只适合OneNET平台，其他平台请使用MQTT_Publish（）)
参数：*topic 发布的主题
       *id   id 格式：char * id = "{\"ds_id\":\"data\"}
       *data  数据；
       datalen：数据的长度		
返回值：无
*/
uint8_t MQTT_PublishHex(char *topic, char *id, uint8_t *data, uint32_t datalen)
{
	
	uint32_t link = 0;			//数据拼接标识
	uint32_t linkdata = 0;
	uint32_t idLength = 0;		//数据id长度
	
		
	uint8_t payloadBuf[BUFMAX-3] = {0};	//存放拼接后的数组,因为OneNET需要添加三位标识所以减去3
	
	uint8_t buf[BUFMAX];					//存放序列化后的数据
	
	uint32_t buflen = sizeof(buf);	    //序列化数组长度
	
	uint32_t payloadlen,len;				//有效负载的长度，MQTT包的总长度
	
	uint8_t *payload;					//有效负载数据
	
	MQTTString topicString = MQTTString_initializer;
	
	idLength = strlen(id);

	payloadlen = idLength + datalen + 3 + 4;			
	
	payloadBuf[0] = 0x02;				//上传类型2 二进制格式
	payloadBuf[1] = (idLength>>8) & 0xff;//上传数据长度  高八位
	payloadBuf[2] = idLength & 0xff;	    //上传数据长度  低八位
	
	for(; link<idLength; link++)
	{
		payloadBuf[3 + link] = id[link];	//拼接字符
	}
	payloadBuf[3+link] = (datalen>>24) & 0xff;	
	
	payloadBuf[4+link] = (datalen>>16) & 0xff;
	
	payloadBuf[5+link] = (datalen>>8) & 0xff;
	
	payloadBuf[6+link] = datalen & 0xff;
	
	
	for(; linkdata<idLength; linkdata++)
	{
		payloadBuf[7+link+linkdata] = data[linkdata]; //拼接字符
	}
	
	payload = (uint8_t *)payloadBuf;		
	topicString.cstring = topic;		  //上传的主题
	
	len = MQTTSerialize_publish(buf, buflen, 0, 0, 0, 0, topicString, payload, payloadlen); //序列化数据。返回数据包的总长度
	
	MQTT_testTem_Send(buf, len);
	
	return 1;
}

/**********************************************************
*功  能：以Json格式上传数据到OneNET  (只适合OneNET平台，其他平台请使用my_mqttPublish（）)
*参  数：topic：发布的主题；str 上传的数据格式如下：
		char * payload_onenet = "{ \"datastreams\":[{\"id\":\"Tempreture\",\"datapoints\":[{\"value\":36}]}]}";
*返回值：无
**********************************************************/

void PublishJson(char *str)
{
	uint32_t link =0;			//数据拼接
	uint32_t botyLength = 0;		//数据长度
		
	uint8_t payloadBuf[BUFMAX-3] = {0};	//存放拼接后的数组,因为OneNET需要添加三位标识所以减去3
	
	uint8_t buf[BUFMAX];					//存放序列化后的数据
	
	uint32_t buflen = sizeof(buf);					//序列化数组长度
	
	uint32_t payloadlen,len;							//有效负载的长度，MQTT包的总长度
	
	uint8_t *payload;								//有效负载数据
	
	MQTTString topicString = MQTTString_initializer;
	

	botyLength = strlen(str);
	payloadlen = botyLength+3;
	
	
	payloadBuf[0] = 0x03;						//上传类型1 json格式
	payloadBuf[1] = (botyLength>>8)&0xff;		//上传数据长度  高八位
	payloadBuf[2] = (botyLength)&0xff;			//上传数据长度  低八位
	
	for(;link<botyLength;link++)
	{
		payloadBuf[3+link] = str[link];			//拼接字符
	}
	
	
	payload=(uint8_t *)payloadBuf;					//
	topicString.cstring = platform_topic_PusName;				//上传的主题
	

	len = MQTTSerialize_publish(buf, buflen, 0, 0, 0, 0, topicString, payload, payloadlen);		//序列化数据。返回数据包的总长度
	
	Delay_ms(50);//等待50毫秒，防止串口上一条数据数据还未清除
	
	MQTT_testTem_Send(buf,len);
	return ;
}

void MQTT_Heartbeat(void)
{
	uint8_t buf[] = {0xC0,0x00};
	if(mqtt_connect_state)
	{
		MQTT_testTem_Send(buf,2);
		mqtt_connect_state = 0;
	}
}

void Platform_Auto_Login(void)
{
	ESP8266_Software_Init();
	MQTT_Software_Init();
}
extern uint16_t device[13][10];

static char *out;
static char sdat[0x450] = { 0 }; // 发布 JSON 的长度
static cJSON *bkrc_id, *receive_id, *testTem, *tems;

void MQTT_Pub(void) 
{

        // 生成 JSON 格式
        bkrc_id = cJSON_CreateObject();
        if (bkrc_id == NULL) return; // 检查内存分配

        cJSON_AddStringToObject(bkrc_id	,"sign"			,"YOUR_DEVICE_ID");
        cJSON_AddStringToObject(bkrc_id	,"type"			,"1");
        cJSON_AddItemToObject(bkrc_id	,"data"			,testTem = cJSON_CreateObject());

		cJSON_AddItemToObject(testTem	,"SENSOR"		,tems = cJSON_CreateObject());
        cJSON_AddNumberToObject(tems	,"CO2"			,Sensor_Data[1]);
		cJSON_AddNumberToObject(tems	,"CH2O"			,Sensor_Data[2]);
		cJSON_AddNumberToObject(tems	,"TVOC"			,Sensor_Data[3]);
        cJSON_AddNumberToObject(tems	,"PM25"			,Sensor_Data[4]);
		cJSON_AddNumberToObject(tems	,"PM10"			,Sensor_Data[5]);
		cJSON_AddNumberToObject(tems	,"TEMP"			,Sensor_Data[6]);
        cJSON_AddNumberToObject(tems	,"HUMI"			,Sensor_Data[7]);
		cJSON_AddNumberToObject(tems	,"BH1750"		,result1750);	
		cJSON_AddNumberToObject(tems	,"Weigh"		,(int)Weight_object);
	
	
	
        out = cJSON_Print(bkrc_id); // 转化为字符串
        if (out != NULL) 
		{
            // 确保不会发生溢出
            snprintf(sdat, sizeof(sdat), "%s", out);
            MQTT_Publish(sdat); // 将提取内容发布
            free(out); // 释放
        }

        cJSON_Delete(bkrc_id); // 释放
        mqtt_publish_state = 0;

//    MQTT_Heartbeat(); // 定时心跳包
}
