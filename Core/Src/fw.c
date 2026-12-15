/**
  ******************************************************************************
  * @file           : fw.c
  * @author         : Ajay Shah
  * @brief          : All firmware logic here
  ******************************************************************************
  */
#include "fw.h"


void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin){
  static const int8_t debounce_table[16] = {
                    /* now = 00  now = 01  now = 10  now = 11 */
    /* prev = 00 */ 0,   -1,    +1,   0,
    /* prev = 01 */+1,    0,     0,  -1,
    /* prev = 10 */-1,    0,    0, +1,
    /* prev = 11 */0,  +1,   -1,  0
    };

  if(GPIO_Pin == ENC1_CLK_Pin || GPIO_Pin == ENC1_DT_Pin){
    static uint8_t prev = 0b11;
    static int8_t subcount = 0x00;

    uint8_t now = HAL_GPIO_ReadPin(ENC1_CLK_GPIO_Port, ENC1_CLK_Pin) << 1 | HAL_GPIO_ReadPin(ENC1_DT_GPIO_Port, ENC1_DT_Pin);
    subcount += debounce_table[(prev << 2) | (now)];
    if (now == 0b11 && subcount != 4 && subcount != -4){
      subcount = 0; 
    }
    else if (now == 0b11 && subcount == 4){
      enc1_cw_received++;
      subcount = 0;
    }
    else if (now == 0b11 && subcount == -4){
      enc1_ccw_received++;
      subcount = 0;
    }
    prev = now;
  }

  if(GPIO_Pin == ENC2_CLK_Pin || GPIO_Pin == ENC2_DT_Pin){
    static uint8_t prev = 0b11;
    static int8_t subcount = 0x00;

    uint8_t now = HAL_GPIO_ReadPin(ENC2_CLK_GPIO_Port, ENC2_CLK_Pin) << 1 | HAL_GPIO_ReadPin(ENC2_DT_GPIO_Port, ENC2_DT_Pin);
    subcount += debounce_table[(prev << 2) | (now)];
    if (now == 0b11 && subcount != 4 && subcount != -4){
      subcount = 0; 
    }
    else if (now == 0b11 && subcount == 4){
      enc2_cw_received++;
      subcount = 0;
    }
    else if (now == 0b11 && subcount == -4){
      enc2_ccw_received++;
      subcount = 0;
    }
    prev = now;
  }
}


void fw_init(void){
  fw_loop();
}

void fw_loop(){
  extern USBD_HandleTypeDef hUsbDeviceFS;
  while (1){ 
    /* Set ENC1 Values in USB Report */
    if(enc1_cw_sent != enc1_cw_received){
      report |= ENC1_CW;
      enc1_cw_sent++;
    }
    else if(enc1_ccw_sent != enc1_ccw_received){
      report |= ENC1_CCW;
      enc1_ccw_sent++;
    }

    /* Set ENC2 Values in USB Report */
    if(enc2_cw_sent != enc2_cw_received){
      report |= ENC2_CW;
      enc2_cw_sent++;
    }
    else if(enc2_ccw_sent != enc2_ccw_received){
      report |= ENC2_CCW;
      enc2_ccw_sent++;
    }
    
    
    uint32_t start_time = HAL_GetTick();
    while (HAL_GetTick()-start_time < 50 ){
      USBD_CUSTOM_HID_SendReport(&hUsbDeviceFS, &report, 1);
    }

    /* Reset ENC1 Values back to 0 */
    report &= (~ENC1_CW);
    report &= (~ENC1_CCW);

    /* Reset ENC2 Values back to 0 */
    report &= (~ENC2_CW);
    report &= (~ENC2_CCW);
  }
}