#include "single shot.h"
#include "main.h"

#define DROP_SPEED 130     // 摩擦轮掉速阈值
#define STOP_TIME  3000    // 单发停顿时间

uint8_t single_state = 0;  // 0 = 等待单发，1 = 停机中
uint32_t stop_start_time = 0;

extern float actual_speed_2;   // 摩擦轮2
extern float actual_speed_3;   // 摩擦轮3
extern int16_t fw_torque1;
extern int16_t fw_torque2;
extern int16_t fw_torque3;

float last_fw_speed = 0;
int16_t Single_Shoot_Detect()
{
	if(actual_speed_2<3700||actual_speed_3<3700)  return 1;
		else return 0;
}

// 单发检测
// uint8_t Single_Shoot_Detect(void)
// {
//     static float last_fw_speed = 0;
//     float fw_speed_now = (actual_speed_2 + actual_speed_3) * 0.5f;

//     static uint8_t state = 0;   
//     static uint32_t stop_start = 0;

//     // 状态 0：等待触发
//     if(state == 0)
//     {
//         if(last_fw_speed - fw_speed_now > 300) // DROP
//         {
//             state = 1;
//             stop_start = HAL_GetTick();
//             TX_SHOT( -fw_torque2, fw_torque3);
//         }
//     }
//     // 状态 1：停止时间
//     else if(state == 1)
//     {
//         if(HAL_GetTick() - stop_start < 3000) // STOP_TIME
//         {
//             TX_SHOT( -fw_torque2, fw_torque3);
//         }
//         else
//         {
//             // 单发完成
//             state = 0;
//             last_fw_speed = fw_speed_now;
//             return 1;
//         }
//     }

//     last_fw_speed = fw_speed_now;
//     return 0;
// }

