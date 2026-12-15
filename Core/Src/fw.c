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
#include "fw.h"

/*** Start Private Typedefs ***/
typedef enum{
  ENC_PRESSED,
  ENC_RELEASE_GAP  
} enc_state_t;
/*** End Private Typedefs ***/

/*** Start Private Variables ***/
// rotenc 1 pvs
static volatile uint32_t enc1_cw_received = 0;
static volatile uint32_t enc1_ccw_received = 0;
static uint32_t enc1_cw_sent = 0;
static uint32_t enc1_ccw_sent = 0;

// rotenc 2 pv
static volatile uint32_t enc2_cw_received = 0;
static volatile uint32_t enc2_ccw_received = 0;
static uint32_t enc2_cw_sent = 0;
static uint32_t enc2_ccw_sent = 0;

static const int8_t enc_debounce_table[16] = {
                    /* now = 00  now = 01  now = 10  now = 11 */
    /* prev = 00 */ 0,   -1,    +1,   0,
    /* prev = 01 */+1,    0,     0,  -1,
    /* prev = 10 */-1,    0,    0, +1,
    /* prev = 11 */0,  +1,   -1,  0
    };

// usb report
static uint8_t report = 0x00;
/*** End Private Variables ***/

/*** Start Interrupt Callbacks ***/
void enc1_isr(){
    static uint8_t prev = 0b11;
    static int8_t subcount = 0x00;

    uint8_t now = HAL_GPIO_ReadPin(ENC1_CLK_GPIO_Port, ENC1_CLK_Pin) << 1 | HAL_GPIO_ReadPin(ENC1_DT_GPIO_Port, ENC1_DT_Pin);
    subcount += enc_debounce_table[(prev << 2) | (now)];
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

void enc2_isr(){
  static uint8_t prev = 0b11;
  static int8_t subcount = 0x00;

  uint8_t now = HAL_GPIO_ReadPin(ENC2_CLK_GPIO_Port, ENC2_CLK_Pin) << 1 | HAL_GPIO_ReadPin(ENC2_DT_GPIO_Port, ENC2_DT_Pin);
  subcount += enc_debounce_table[(prev << 2) | (now)];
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

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin){
  if(GPIO_Pin == ENC1_CLK_Pin || GPIO_Pin == ENC1_DT_Pin) enc1_isr();
  if(GPIO_Pin == ENC2_CLK_Pin || GPIO_Pin == ENC2_DT_Pin) enc2_isr();
}
/*** End Interrupt Callbacks ***/

/*** Start Peripheral Updates ***/
//enc helper
void select_cw_or_cww(bool enc1, bool* past_choice){
  if (enc1){// if one of them is not waiting, then select the other one
    if((enc1_cw_sent == enc1_cw_received) || (enc1_ccw_sent == enc1_ccw_received)){
      if(enc1_cw_sent != enc1_cw_received){
        report |= ENC1_CW;
        *past_choice = true;
      }
      else if(enc1_ccw_sent != enc1_ccw_received){
        report |= ENC1_CCW;
        *past_choice = false;
      }
    }
    // otherwise alternate
    else if (*past_choice){
      report |= ENC1_CCW;
      *past_choice = false;
    }
    else{
      report |= ENC1_CW;
      *past_choice = true;
    }
  }
  else{
    if((enc2_cw_sent == enc2_cw_received) || (enc2_ccw_sent == enc2_ccw_received)){
      if(enc2_cw_sent != enc2_cw_received){
        report |= ENC2_CW;
        *past_choice = true;
      }
      else if(enc2_ccw_sent != enc2_ccw_received){
        report |= ENC2_CCW;
        *past_choice = false;
      }
    }
    // otherwise alternate
    else if (*past_choice){
      report |= ENC2_CCW;
      *past_choice = false;
    }
    else{
      report |= ENC2_CW;
      *past_choice = true;
    }
  }
}
void enc_update(){
  static enc_state_t enc1_state = ENC_RELEASE_GAP;
  static enc_state_t enc2_state = ENC_RELEASE_GAP;
  static bool enc1_pressed_is_cw = true;
  static bool enc2_pressed_is_cw = true;
  static uint32_t enc1_saved = 0;
  static uint32_t enc2_saved = 0;

  switch(enc1_state){
    case ENC_PRESSED:
      if(HAL_GetTick() - enc1_saved < USB_PACKET_DELAY){
        break;
      }
      else{
        if(enc1_pressed_is_cw) enc1_cw_sent++;
        else enc1_ccw_sent++;
        report &= ~ENC1_CW;
        report &= ~ENC1_CCW;
        enc1_saved = HAL_GetTick();
        enc1_state   = ENC_RELEASE_GAP;
        break;
      }
      break;
    case ENC_RELEASE_GAP:
      if(HAL_GetTick() - enc1_saved < USB_PACKET_DELAY){
        break;
      }
      else if((enc1_cw_sent == enc1_cw_received) && (enc1_ccw_sent == enc1_ccw_received)){
        break;
      }
      else{
        select_cw_or_cww(true, &enc1_pressed_is_cw);
        enc1_saved = HAL_GetTick();
        enc1_state = ENC_PRESSED;
        break;
      }
  }

  switch(enc2_state){
    case ENC_PRESSED:
      if(HAL_GetTick() - enc2_saved < USB_PACKET_DELAY){
        break;
      }
      else{
        if(enc2_pressed_is_cw) enc2_cw_sent++;
        else enc2_ccw_sent++;
        report &= ~ENC2_CW;
        report &= ~ENC2_CCW;
        enc2_saved = HAL_GetTick();
        enc2_state = ENC_RELEASE_GAP;
        break;
      }
      break;
    case ENC_RELEASE_GAP:
      if(HAL_GetTick() - enc2_saved < USB_PACKET_DELAY){
        break;
      }
      else if((enc2_cw_sent == enc2_cw_received) && (enc2_ccw_sent == enc2_ccw_received)){
        break;
      }
      else{
        select_cw_or_cww(false, &enc2_pressed_is_cw);
        enc2_saved = HAL_GetTick();
        enc2_state = ENC_PRESSED;
        break;
      }
  }
}
/*** End Peripheral Updates ***/


/*** Start Main Code ***/
void fw_init(void){
}

void fw_loop(){
  extern USBD_HandleTypeDef hUsbDeviceFS;
  while (1){ 
    enc_update();
    USBD_CUSTOM_HID_SendReport(&hUsbDeviceFS, &report, 1);
  }
}
/*** End Main Code ***/