#include "Senddata.h"
#include "main.h"
#include "slave.h"
#include <string.h>
#include "Relay.h"
#include "SteerGear.h"


//// 将Data结构体转换为uint8_t数组
void DataToArray(SaveDataTypeDef data, size_t data_size)
{
	uint8_t buffer[data_size+3], index = 2;
	uint16_t Data_Temp;

    buffer[0] = 0x55; // 帧头高字节
    buffer[1] = 0xAA; // 帧头低字节

	// 1. 光照度
	buffer[index++] = (uint8_t)(data.light >> 8);
	buffer[index++] = (uint8_t)(data.light & 0xFF);

	// 2. 温度 (float *10)
	Data_Temp = (uint16_t)(data.temp * 10);
	buffer[index++] = Data_Temp >> 8;
	buffer[index++] = Data_Temp & 0xFF;

	// 3. 湿度
	buffer[index++] = data.humidity;

	// 4. CO2
	buffer[index++] = (uint8_t)(data.co2 >> 8);
	buffer[index++] = (uint8_t)(data.co2 & 0xFF);

	// 5. TVOC
	buffer[index++] = (uint8_t)(data.tvoc >> 8);
	buffer[index++] = (uint8_t)(data.tvoc & 0xFF);

	// 6. PM2.5
	buffer[index++] = (uint8_t)(data.air_pm2_5 >> 8);
	buffer[index++] = (uint8_t)(data.air_pm2_5 & 0xFF);

	// 7. PM10
	buffer[index++] = (uint8_t)(data.air_pm10 >> 8);
	buffer[index++] = (uint8_t)(data.air_pm10 & 0xFF);

	// 8. 水位
	buffer[index++] = (uint8_t)(data.water >> 8);
	buffer[index++] = (uint8_t)(data.water & 0xFF);

	// 9. 土壤温度 (float *10)
	Data_Temp = (uint16_t)(data.soil_t * 10);
	buffer[index++] = Data_Temp >> 8;
	buffer[index++] = Data_Temp & 0xFF;

	// 10. 土壤湿度
	buffer[index++] = data.soil_h;

	// 11. 土壤电导率
	buffer[index++] = (uint8_t)(data.soil_e >> 8);
	buffer[index++] = (uint8_t)(data.soil_e & 0xFF);

	// 12. 土壤PH (float *10)
	Data_Temp = (uint16_t)(data.ph * 10);
	buffer[index++] = Data_Temp >> 8;
	buffer[index++] = Data_Temp & 0xFF;

	// 13. 土壤氮
	buffer[index++] = (uint8_t)(data.soil_n >> 8);
	buffer[index++] = (uint8_t)(data.soil_n & 0xFF);

	// 14. 土壤磷
	buffer[index++] = (uint8_t)(data.soil_p >> 8);
	buffer[index++] = (uint8_t)(data.soil_p & 0xFF);

	// 15. 土壤钾
	buffer[index++] = (uint8_t)(data.soil_k >> 8);
	buffer[index++] = (uint8_t)(data.soil_k & 0xFF);

	// 16. 左喷灌状态
	buffer[index++] = data.spray_left;

	// 17. 右喷灌状态
	buffer[index++] = data.spray_right;

	// 18. 土壤传感器状态
	buffer[index++] = data.soil_sensor;

    buffer[index++] = 0xBB; // 帧尾

	USART_SendData(RK3588_COM0, buffer, index);

}


/****************************************************************
功  能：解析 RK3588 下行指令
说  明：只在 RK3588_Poll() 收满一整帧（RK3588_FRAME_LEN 字节）后才会
		真正进入解析，解析完把缓冲和计数清零，准备收下一帧
****************************************************************/
void RK3588_Check(void)
{
  if(RK3588_flag >= RK3588_FRAME_LEN){

  	if(RK3588_RXData[0] == 0x55 && RK3588_RXData[1] == 0xAA) {
		// 2. 判断模式
		switch(RK3588_RXData[2])
		{
			// 喷灌控制帧 0x0A
			case 0x0A:
				// 完整帧：55 AA 0A + 喷灌左 + 喷灌右 + 校验 + BB
				if(RK3588_flag >= RK3588_FRAME_LEN) {
					// 校验帧尾 0xBB
					if(RK3588_RXData[6] == 0xBB && RK3588_RXData[5] == 0xCC) {
						// 更新喷灌状态
						Relay_Handle1(RK3588_RXData[3]);
						Relay_Handle2(RK3588_RXData[4]);
					}
					// 解析完一帧，清空缓冲区
					RK3588_flag = 0;
				}
				break;

			// 土壤检测帧 0x0B
			case 0x0B:
				// 完整帧：55 AA 0B + 土壤检测 + 保留 + 校验 + BB
				if(RK3588_flag >= RK3588_FRAME_LEN) {
					// 校验帧尾 0xBB 和保留位
					if(RK3588_RXData[6] == 0xBB &&
					   RK3588_RXData[5] == 0xCC ) {
						// 更新土壤传感器状态
						St1_Ctrl(RK3588_RXData[3]);
					}
					// 解析完一帧，清空缓冲区
					RK3588_flag = 0;
				}
				break;

			default:
				// 模式不匹配，丢弃
				RK3588_flag = 0;
				break;
		}
			memset(RK3588_RXData, 0, 30);
	}
	RK3588_flag = 0;
  }
}
