#ifndef shooter_H
#define shooter_H

/**********************头文件区***********************/
#include "main.h"       
#include "math.h"
/**********************函数声名区*********************/
void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan);
void TX_CLIP(int16_t torque1);
void TX_SHOT(int16_t torque2, int16_t torque3);





#endif