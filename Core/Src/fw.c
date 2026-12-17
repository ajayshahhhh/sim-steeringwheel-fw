/**
  ******************************************************************************
  * @file           : fw.c
  * @author         : Ajay Shah
  * @brief          : All firmware logic here
  ******************************************************************************
  */

#include "main.h"
#include "stm32f4xx_hal.h"
#include "usb_device.h"
#include "usbd_customhid.h"
#include <stdbool.h>
#include "peripherals/enc.h"
#include "peripherals/matrix.h"
#include "fw.h"




// usb report
static uint16_t report = 0x00;

// peripherals
static enc_t enc1, enc2;
static matrix_btn_t btmtx[BTMTX_NUM_ROWS][BTMTX_NUM_COLS];

/*** Start Interrupt Callbacks ***/


void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin){
  if(GPIO_Pin == ENC1_CLK_Pin || GPIO_Pin == ENC1_DT_Pin) enc_isr(&enc1);
  if(GPIO_Pin == ENC2_CLK_Pin || GPIO_Pin == ENC2_DT_Pin) enc_isr(&enc2);
}
/*** End Interrupt Callbacks ***/


/*** Start Main Code ***/
void fw_init(void){
  // enc1 init
    // cfg
    enc1.clk_pin = ENC1_CLK_Pin;
    enc1.clk_port = ENC1_CLK_GPIO_Port;
    enc1.dt_pin = ENC1_DT_Pin;
    enc1.dt_port = ENC1_DT_GPIO_Port;
    enc1.cw_report_bitmask = ENC1_CW;
    enc1.ccw_report_bitmask  = ENC1_CCW;
    // update
    enc1.state = ENC_RELEASE_GAP;
    enc1.last_pressed_is_cw = true;
    enc1.saved_ms = 0;
    enc1.cw_sent = enc1.ccw_sent = 0;
    // isr
    enc1.cw_received = enc1.ccw_received = 0;
    enc1.prev = 0b11;
    enc1.subcount = 0;
  
  // enc2 init
    // cfg
    enc2.clk_pin = ENC2_CLK_Pin;
    enc2.clk_port = ENC2_CLK_GPIO_Port;
    enc2.dt_pin = ENC2_DT_Pin;
    enc2.dt_port = ENC2_DT_GPIO_Port;
    enc2.cw_report_bitmask = ENC2_CW;
    enc2.ccw_report_bitmask  = ENC2_CCW;
    // update
    enc2.state = ENC_RELEASE_GAP;
    enc2.last_pressed_is_cw = true;
    enc2.saved_ms = 0;
    enc2.cw_sent = enc2.ccw_sent = 0;
    // isr
    enc2.cw_received = enc2.ccw_received = 0;
    enc2.prev = 0b11;
    enc2.subcount = 0;

  // button matrix init
  btn_init(&btmtx[0][0], BTMTX_COL1_GPIO_Port, BTMTX_COL1_Pin, BTMTX_ROW1_GPIO_Port, BTMTX_ROW1_Pin, BTN1);
  btn_init(&btmtx[0][1], BTMTX_COL2_GPIO_Port, BTMTX_COL2_Pin, BTMTX_ROW1_GPIO_Port, BTMTX_ROW1_Pin, BTN2);
  btn_init(&btmtx[0][2], BTMTX_COL3_GPIO_Port, BTMTX_COL3_Pin, BTMTX_ROW1_GPIO_Port, BTMTX_ROW1_Pin, BTN3);
  btn_init(&btmtx[0][3], BTMTX_COL4_GPIO_Port, BTMTX_COL4_Pin, BTMTX_ROW1_GPIO_Port, BTMTX_ROW1_Pin, BTN4);
  
  btn_init(&btmtx[1][0], BTMTX_COL1_GPIO_Port, BTMTX_COL1_Pin, BTMTX_ROW2_GPIO_Port, BTMTX_ROW2_Pin, BTN5);
  btn_init(&btmtx[1][1], BTMTX_COL2_GPIO_Port, BTMTX_COL2_Pin, BTMTX_ROW2_GPIO_Port, BTMTX_ROW2_Pin, BTN6);
  btn_init(&btmtx[1][2], BTMTX_COL3_GPIO_Port, BTMTX_COL3_Pin, BTMTX_ROW2_GPIO_Port, BTMTX_ROW2_Pin, BTN7);
  btn_init(&btmtx[1][3], BTMTX_COL4_GPIO_Port, BTMTX_COL4_Pin, BTMTX_ROW2_GPIO_Port, BTMTX_ROW2_Pin, BTN8);

  btn_init(&btmtx[2][0], BTMTX_COL1_GPIO_Port, BTMTX_COL1_Pin, BTMTX_ROW3_GPIO_Port, BTMTX_ROW3_Pin, BTN9);
  btn_init(&btmtx[2][1], BTMTX_COL2_GPIO_Port, BTMTX_COL2_Pin, BTMTX_ROW3_GPIO_Port, BTMTX_ROW3_Pin, BTN10);
  btn_init(&btmtx[2][2], BTMTX_COL3_GPIO_Port, BTMTX_COL3_Pin, BTMTX_ROW3_GPIO_Port, BTMTX_ROW3_Pin, BTN11);
  btn_init(&btmtx[2][3], BTMTX_COL4_GPIO_Port, BTMTX_COL4_Pin, BTMTX_ROW3_GPIO_Port, BTMTX_ROW3_Pin, BTN12);
  

  
}

void fw_loop(){
  extern USBD_HandleTypeDef hUsbDeviceFS;
  while (1){ 
    uint16_t tempReport = 0; // make sure to update size as report grows!!
    tempReport |= enc_update(&enc1);
    tempReport |= enc_update(&enc2);
    for(size_t i = 0; i < BTMTX_NUM_ROWS; i++){
      for(size_t j = 0; j < BTMTX_NUM_COLS; j++){
        tempReport |= btn_update(&btmtx[i][j]);
      }
    }
    report = tempReport;
    USBD_CUSTOM_HID_SendReport(&hUsbDeviceFS, (uint8_t*)&report, sizeof(report));
  }
}
/*** End Main Code ***/