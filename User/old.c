// __weak void Shooter_Task(void const * argument)
// {
//    /* USER CODE BEGIN StartDefaultTask */
//   Filter();

//   static uint32_t press_start_time = 0;
//    static uint32_t last_control_time =0;
//     static uint8_t fire_mode = 0;          // 0=未按下，1=按下未发射，2=单发完成持续按下  
//   /* Infinite loop */
//   for(;;)
//   {
//    uint32_t now = HAL_GetTick();

//     if(now - last_control_time >= 1)
//     {
//         last_control_time = now;

//         RC_ctrl_t* rc = get_remote_control_point();

//         /* ----  ---- */
//         if(rc->s[0] != 1)
//         {
//           int16_t fw_torque2 = (int16_t)Speed_PID2(55.0f,0.0f,20.0f,0);
//           int16_t fw_torque3 = (int16_t)Speed_PID3(55.0f,0.0f,20.0f,0);
//           TX_CLIP(0);
//           TX_SHOT(fw_torque2, fw_torque3);
//         }
//         else
//         {
//           fw_torque2 = (int16_t)Speed_PID2(55.0f,0.0f,20.0f,-6500);
//           fw_torque3 = (int16_t)Speed_PID3(55.0f,0.0f,20.0f,6500);
//           TX_SHOT(fw_torque2, fw_torque3);
        
//         // uint16_t fire_input = (rc->ch[4] >= 600) ? 1 : 0;
//       if(rc->ch[4] >= 600&&fire_mode==0)
// 					{
// 						fw_torque1 = Speed_PID1(55.0f, 0.0f, 0.0f, 3000.0f);
// 						TX_CLIP(fw_torque1);
// 						press_start_time=HAL_GetTick();
// 						fire_mode=1;
// 					}
// 					if(rc->ch[4] >= 600&&fire_mode==1)
// 					{
// 						fw_torque1 = Speed_PID1(55.0f, 0.0f, 0.0f, 3000.0f);
// 						TX_CLIP(fw_torque1);
// 						if(Single_Shoot_Detect()==1&&HAL_GetTick()-press_start_time<500)
// 						{
// 							fw_torque2=Speed_PID2(55.0f, 0.0f, 20.0f,0);
// 							fw_torque3=Speed_PID3(55.0f, 0.0f, 20.0f,0);
// 							TX_CLIP(0);
// 							TX_SHOT(fw_torque2,fw_torque3);
// 							fire_mode=0;
// 						}
// 						else if(HAL_GetTick()-press_start_time>500)
// 						{
// 							fw_torque1 = Speed_PID1(55.0f, 0.0f, 0.0f, 2000.0f);
// 							TX_CLIP(fw_torque1);
// 							fire_mode=2;
// 						}
//           }
//        if(fire_mode==2)
// 						{
// 							fw_torque1 = Speed_PID1(55.0f, 0.0f, 0.0f, 3000.0f);
// 							TX_CLIP(fw_torque1);
// 						}
// 						if(rc->ch[4]<600) fire_mode=0;
// 						if(fire_mode==0&&rc->ch[4]<580)
// 						{
// 							TX_CLIP(0);
// 						}
//           }
//          last_control_time = now;
//         }
//         osDelay(5);
//         }

//      // end 5ms
//   /* USER CODE END Shooter_Task */
// }