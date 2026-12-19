#include "key.h"
#include "gd32f10x_eval.h"

void KEY_Init(void)
{
	gd_eval_key_init(SW1, KEY_MODE_GPIO);
	gd_eval_key_init(SW2, KEY_MODE_GPIO);
	gd_eval_key_init(SW3, KEY_MODE_GPIO);
	gd_eval_key_init(SW4, KEY_MODE_GPIO);
}


/**********************************************************
功  能：按键扫描函数,每次只能按一个按键
参  数：Mode   0:按下立即返回键值			
              1:按下后松开才返回键值	
返回值：返回按键值（1=K1 2=K2 3=K3 4=K4 0=无按键）
说  明：含10ms软件消抖，支持多键屏蔽（仅单键有效）
**********************************************************/
uint8_t Key_Scan(uint8_t Mode)
{
    uint8_t key_value = 0 , key = 0 ;
    
    // 同时读取四个键值（组合为4位二进制数）
    key_value = READ_K1()<<3 | READ_K2()<<2 | READ_K3()<<1 | READ_K4() ;
    
    // 判断是否有按键按下
    if( key_value != 0 )
    {
        // 延时10ms消抖
        Delay_ms(10);
        // 再次读取键值确认
        key_value = READ_K1()<<3 | READ_K2()<<2 | READ_K3()<<1 | READ_K4() ;
        
        // 消抖后仍有按键按下
        if( key_value != 0 )
        {
            // 判断具体按键（仅支持单键）
            switch( key_value )
            {
                case (1<<3):  key = 1; break; // K1按下
                case (1<<2):  key = 2; break; // K2按下
                case (1<<1):  key = 3; break; // K3按下
                case 1:       key = 4; break; // K4按下
                default:      key = 0; break; // 多键同时按下，无效
            }
            
            // 模式1：等待按键松开后再返回
            if(Mode == 1)
            {
                // 循环读取，直到按键释放
                do{
                    key_value = READ_K1()<<3 | READ_K2()<<2 | READ_K3()<<1 | READ_K4() ;
                }while( key_value != 0 );
            }
        }
    }
    return key;
}
