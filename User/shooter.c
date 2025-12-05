#include "shooter.h"
#include "bsp_Dbus.h"
#include "single shot.h"
/**
  ***************************COPYRIGHT 2023 Architect***************************
  * @file       ShooterTask.c/h
  * @brief      ³õÊ¼»¯£¬PID¼ÆËãº¯Êý£¬CANÊÕ·¢
  * @note
  * @history
  *  Version    Date            Author          Modification
  *  V1.0.0     NOV-25-2025                    1.Íê³É¶Ô·¢Éä»ú¹¹µÄÖØ¹¹
  *
  *
  @verbatim
  ==============================================================================

  ==============================================================================
  @endverbatim
  ***************************COPYRIGHT 2025 Architect***************************
    ********************************************Ñ¹Á¦******************************
  */

/**********************Íâ²¿±äÁ¿Çø ***********************/
extern CAN_HandleTypeDef hcan1;
extern CAN_HandleTypeDef hcan2;
/***************************È«¾Ö±äÁ¿*********************** */
float speed_error_sum1 = 0.0f;
float speed_last_error1 = 0.0f;
float speed_error_sum2 = 0.0f;
float speed_last_error2 = 0.0f;
float speed_error_sum3 = 0.0f;
float speed_last_error3 = 0.0f;
// float actual_speed=0.0f;
float actual_speed_1 = 0.0f;
float actual_speed_2 = 0.0f;
float actual_speed_3 = 0.0f;

float kp1, ki1, kd1;
float kp2, ki2, kd2;
float kp3, ki3, kd3;

float target_speed_1;
float target_speed_2;
float target_speed_3; // clip speed

int16_t shot_speed2 = 0.0f;
int16_t shot_speed3 = 0.0f;
int16_t clip_speed1 = 0.0f;

typedef struct
{
    float target_speed;
    float speed_rpm;
    float pid_speed;

    float target_current;
    uint8_t updated;

} Motor_t;

Motor_t motor[2];

/*********************************º¯ÊýÇø*************************************/
void Filter(void)
{
    CAN_FilterTypeDef filter;
    filter.FilterBank = 0;
    filter.FilterMode = CAN_FILTERMODE_IDMASK;
    filter.FilterScale = CAN_FILTERSCALE_32BIT;
    filter.FilterIdHigh = 0x0000;
    filter.FilterIdLow = 0x0000;
    filter.FilterMaskIdHigh = 0x0000;
    filter.FilterMaskIdLow = 0x0000;
    filter.FilterFIFOAssignment = CAN_RX_FIFO0;
    filter.FilterActivation = ENABLE;

    HAL_CAN_ConfigFilter(&hcan1, &filter);
    HAL_CAN_Start(&hcan1);
    HAL_CAN_ActivateNotification(&hcan1, CAN_IT_RX_FIFO0_MSG_PENDING);

    HAL_CAN_ConfigFilter(&hcan2, &filter);
    HAL_CAN_Start(&hcan2);
    HAL_CAN_ActivateNotification(&hcan2, CAN_IT_RX_FIFO0_MSG_PENDING);
}
void TX_CLIP(int16_t torque1)
{
    CAN_TxHeaderTypeDef tx_header;
    uint32_t mailbox;
    uint8_t data[8] = {0};

    tx_header.StdId = 0x200;
    tx_header.ExtId = 0;
    tx_header.IDE = CAN_ID_STD;
    tx_header.RTR = CAN_RTR_DATA;
    tx_header.DLC = 8;
    tx_header.TransmitGlobalTime = DISABLE;

    data[0] = (torque1 >> 8) & 0xFF;
    data[1] = torque1 & 0xFF;
    data[2] = 0;
    data[3] = 0;
    data[4] = 0;
    data[5] = 0;
    data[6] = 0;
    data[7] = 0;

    HAL_CAN_AddTxMessage(&hcan1, &tx_header, data, &mailbox);
}
void TX_SHOT(int16_t torque2, int16_t torque3)
{
    CAN_TxHeaderTypeDef tx_header;
    uint32_t mailbox;
    uint8_t data[8] = {0};

    tx_header.StdId = 0x200;
    tx_header.ExtId = 0;
    tx_header.IDE = CAN_ID_STD;
    tx_header.RTR = CAN_RTR_DATA;
    tx_header.DLC = 8;
    tx_header.TransmitGlobalTime = DISABLE;

    data[0] = 0;
    data[1] = 0;
    data[2] = (torque2 >> 8) & 0xFF;
    data[3] = torque2 & 0xFF;
    data[4] = (torque3 >> 8) & 0xFF;
    data[5] = torque3 & 0xFF;
    data[6] = 0;
    data[7] = 0;

    HAL_CAN_AddTxMessage(&hcan1, &tx_header, data, &mailbox);
}
int16_t Speed_PID1(float kp, float ki, float kd, float target_speed)
{
    float speed_error1 = target_speed - actual_speed_1; // ï¿½Ù¶ï¿½ï¿½ï¿½î£?ï¿½ï¿½ï¿½ï¿½ï¿½â²¿ï¿½ï¿½ï¿½ï¿½
    speed_error_sum1 += speed_error1;                   //

    if (speed_error_sum1 > 800.0f)
        speed_error_sum1 = 800.0f;
    if (speed_error_sum1 < -800.0f)
        speed_error_sum1 = -800.0f;

    float speed_change1 = speed_error1 - speed_last_error1; // ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½

    float output1 = kp * speed_error1 + ki * speed_error_sum1 + kd * speed_change1;
    if (output1 > 20000)
        output1 = 20000;
    if (output1 < -20000)
        output1 = -20000;

    speed_last_error1 = speed_error1;
    return output1;
}
float speed_error = 0;
float output2 = 0;
int16_t Speed_PID2(float kp, float ki, float kd, float target_speed)
{
    speed_error = target_speed - actual_speed_2; // ï¿½Ù¶ï¿½ï¿½ï¿½î£?ï¿½ï¿½ï¿½ï¿½ï¿½â²¿ï¿½ï¿½ï¿½ï¿½
    speed_error_sum2 += speed_error;             //

    if (speed_error_sum2 > 800.0f)
        speed_error_sum2 = 800.0f;
    if (speed_error_sum2 < -800.0f)
        speed_error_sum2 = -800.0f;

    float speed_change2 = speed_error - speed_last_error2; // ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½

    output2 = kp * speed_error + ki * speed_error_sum2 + kd * speed_change2;

    if (output2 > 20000)
        output2 = 20000;
    if (output2 < -20000)
        output2 = -20000;

    speed_last_error2 = speed_error;
    return output2;
}
int16_t Speed_PID3(float kp, float ki, float kd, float target_speed)
{
    float speed_error = target_speed - actual_speed_3; // ï¿½Ù¶ï¿½ï¿½ï¿½î£?ï¿½ï¿½ï¿½ï¿½ï¿½â²¿ï¿½ï¿½ï¿½ï¿½
    speed_error_sum3 += speed_error;                   //

    if (speed_error_sum3 > 800.0f)
        speed_error_sum3 = 800.0f;
    if (speed_error_sum3 < -800.0f)
        speed_error_sum3 = -800.0f;

    float speed_change3 = speed_error - speed_last_error3; // ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½

    float output3 = kp * speed_error + ki * speed_error_sum3 + kd * speed_change3;

    if (output3 > 20000)
        output3 = 20000;
    if (output3 < -20000)
        output3 = -20000;

    speed_last_error3 = speed_error;
    return output3;
}
void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan)
{
    uint8_t RxData[8];
    CAN_RxHeaderTypeDef RxHeader;
    HAL_CAN_GetRxMessage(hcan, CAN_RX_FIFO0, &RxHeader, RxData);
    if (hcan->Instance == CAN1)
    {
        if (RxHeader.StdId >= 0x201 && RxHeader.StdId <= 0x203)
        {
            switch (RxHeader.StdId)
            {
            case 0x201:

                clip_speed1 = (int16_t)((RxData[2] << 8) | RxData[3]);
                
                actual_speed_1 = clip_speed1;
                break;
            case 0x202:
                shot_speed2 = (int16_t)((RxData[2] << 8) | RxData[3]);
                actual_speed_2 = shot_speed2;
                break;
            case 0x203:
                shot_speed3 = (int16_t)((RxData[2] << 8) | RxData[3]);
                actual_speed_3 = shot_speed3;
                break;
            }
        }
    }
} 

/**********************ÈÎÎñº¯Êý**************************/
 void Shooter_Task(void const * argument)
 {
    Filter();

  static uint32_t press_start_time = 0;
   static uint32_t last_control_time =0;
    static uint8_t fire_mode = 0;          // 0=Î´°´ÏÂ£¬1=°´ÏÂÎ´·¢Éä£¬2=µ¥·¢Íê³É³ÖÐø°´ÏÂ  
    int16_t fw_torque1 = 0;
    int16_t fw_torque2 = 0;
    int16_t fw_torque3 = 0;

  for(;;)
  {
   uint32_t now = HAL_GetTick();

    if(now - last_control_time >= 1)
    {
        last_control_time = now;

        RC_ctrl_t* rc = get_remote_control_point();

        /* ----  ---- */
        if(rc->s[0] != 1)
        {
          fw_torque2 = (int16_t)Speed_PID2(55.0f,0.0f,20.0f,0);
          fw_torque3 = (int16_t)Speed_PID3(55.0f,0.0f,20.0f,0);
          TX_CLIP(0);
          TX_SHOT(fw_torque2, fw_torque3);
        }
        else
        {
          fw_torque2 = (int16_t)Speed_PID2(55.0f,0.0f,20.0f,-6500);
          fw_torque3 = (int16_t)Speed_PID3(55.0f,0.0f,20.0f,6500);
          TX_SHOT(fw_torque2, fw_torque3);
        
        // uint16_t fire_input = (rc->ch[4] >= 600) ? 1 : 0;
      if(rc->ch[4] >= 600&&fire_mode==0)
					{
						fw_torque1 = Speed_PID1(55.0f, 0.0f, 0.0f, 3000.0f);
						TX_CLIP(fw_torque1);
						press_start_time=HAL_GetTick();
						fire_mode=1;
					}
					if(rc->ch[4] >= 600&&fire_mode==1)
					{
						fw_torque1 = Speed_PID1(55.0f, 0.0f, 0.0f, 3000.0f);
						TX_CLIP(fw_torque1);
						if(Single_Shoot_Detect()==1&&HAL_GetTick()-press_start_time<500)
						{
							fw_torque2=Speed_PID2(55.0f, 0.0f, 20.0f,0);
							fw_torque3=Speed_PID3(55.0f, 0.0f, 20.0f,0);
							TX_CLIP(0);
							TX_SHOT(fw_torque2,fw_torque3);
							fire_mode=0;
						}
						else if(HAL_GetTick()-press_start_time>500)
						{
							fw_torque1 = Speed_PID1(55.0f, 0.0f, 0.0f, 2000.0f);
							TX_CLIP(fw_torque1);
							fire_mode=2;
						}
          }
       if(fire_mode==2)
						{
							fw_torque1 = Speed_PID1(55.0f, 0.0f, 0.0f, 3000.0f);
							TX_CLIP(fw_torque1);
						}
						if(rc->ch[4]<600) fire_mode=0;
						if(fire_mode==0&&rc->ch[4]<580)
						{
							TX_CLIP(0);
						}
          }
         last_control_time = now;
        }
        osDelay(5);
        }
    
 }