#ifndef _SENDDATA_H_
#define _SENDDATA_H_

#include "gd32f10x_eval.h"
#include "systick.h"
#include <stdio.h>

// 数据结构体
typedef struct {	
	uint16_t	light;			//光照度
	float		temp;			//温度
	uint8_t		humidity;		//湿度
	uint16_t	co2;			//二氧化碳
	uint16_t	tvoc;			//TVOC
	uint16_t 	air_pm2_5;     	// 空气质量PM2.5
    uint16_t 	air_pm10;       // 空气质量PM10
	uint16_t 	water;          // 水位
	float		soil_t;			//土壤温度
	uint8_t 	soil_h;			//土壤湿度
	uint16_t 	soil_e;			//土壤电导率	
	float		ph;				//土壤PH
	uint16_t 	soil_n;         // 土壤氮含量
    uint16_t 	soil_p;         // 土壤磷含量
    uint16_t 	soil_k;         // 土壤钾含量
	uint8_t 	spray_left;    // 左喷灌状态：0=关闭，1=开启
    uint8_t 	spray_right;   // 右喷灌状态：0=关闭，1=开启
    uint8_t 	soil_sensor;   // 土壤传感器状态：0=未插入，1=已插入
} SaveDataTypeDef ;


extern SaveDataTypeDef  SaveData ;

void RK3588_Check(void);
void DataToArray(SaveDataTypeDef data, size_t data_size);

#endif /* PROTOCOL_H_ */
