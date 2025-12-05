#ifndef SINGLE_SHOT_H
#include "struct_typedef.h"
#include "main.h"
#include "cmsis_os.h"
#include "can.h"
#include "dma.h"
#include "usart.h"
#include "gpio.h"
// void Set_FrictionOrFeeder_Torque0(int16_t torque1,int16_t torque2,int16_t torque3,int16_t torque4)
// {
//     CAN_TxHeaderTypeDef tx_header;
//     uint32_t mailbox;
//     uint8_t data[8] = {0};
    
//     tx_header.StdId = 0x200;
//     tx_header.ExtId = 0;
//     tx_header.IDE = CAN_ID_STD;
//     tx_header.RTR = CAN_RTR_DATA;
//     tx_header.DLC = 8;
//     tx_header.TransmitGlobalTime = DISABLE;
    
// 		data[0] = (torque1 >> 8) & 0xFF;
//     data[1] = torque1 & 0xFF;
//     data[2] = (torque2 >> 8) & 0xFF;
//     data[3] = torque2 & 0xFF;
//     data[4] = (torque3 >> 8) & 0xFF;
//     data[5] = torque3 & 0xFF;
//     data[6] = 0;
//     data[7] = 0;
    
//     HAL_CAN_AddTxMessage(&hcan1, &tx_header, data, &mailbox);
// }
// void TX_SHOT(int16_t torque2,int16_t torque3)
// {
//     CAN_TxHeaderTypeDef tx_header;
//     uint32_t mailbox;
//     uint8_t data[8] = {0};
    
//     tx_header.StdId = 0x200;
//     tx_header.ExtId = 0;
//     tx_header.IDE = CAN_ID_STD;
//     tx_header.RTR = CAN_RTR_DATA;
//     tx_header.DLC = 8;
//     tx_header.TransmitGlobalTime = DISABLE;
    
// 		data[0] = 0;
//     data[1] =0;
//     data[2] = (torque2 >> 8) & 0xFF;
//     data[3] = torque2 & 0xFF;
//     data[4] = (torque3 >> 8) & 0xFF;
//     data[5] = torque3 & 0xFF;
//     data[6] = 0;
//     data[7] = 0;
    
//     HAL_CAN_AddTxMessage(&hcan1, &tx_header, data, &mailbox);
// }
// void TX_CLIP(int16_t torque1,int16_t torque2,int16_t torque3,int16_t torque4)
// {
//     CAN_TxHeaderTypeDef tx_header;
//     uint32_t mailbox;
//     uint8_t data[8] = {0};
    
//     tx_header.StdId = 0x200;
//     tx_header.ExtId = 0;
//     tx_header.IDE = CAN_ID_STD;
//     tx_header.RTR = CAN_RTR_DATA;
//     tx_header.DLC = 8;
//     tx_header.TransmitGlobalTime = DISABLE;
    
// 		data[0] = (torque1 >> 8) & 0xFF;
//     data[1] = torque1 & 0xFF;
//     data[2] = 0;
//     data[3] = 0;
//     data[4] = 0;
//     data[5] = 0;
//     data[6] = 0;
//     data[7] = 0;
    
//     HAL_CAN_AddTxMessage(&hcan1, &tx_header, data, &mailbox);
// }
#define SINGLE_SHOT_H
#endif