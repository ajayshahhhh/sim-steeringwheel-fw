/**
  ******************************************************************************
  * @file           : enc.c
  * @author         : Ajay Shah
  * @brief          : ROTENC struct and updating logic here
  ******************************************************************************
***/

#include "main.h"
#include "stm32f4xx_hal.h"
#include "peripherals/enc.h"


// select sending cw or ccw update
uint8_t  select_cw_or_cww(enc_t* enc){
  if((enc->cw_sent == enc->cw_received) || (enc->ccw_sent == enc->ccw_received)){
    if(enc->cw_sent != enc->cw_received){
      enc->last_pressed_is_cw = true;
      return enc->cw_report_bitmask;
    }
    else if(enc->ccw_sent != enc->ccw_received){
      enc->last_pressed_is_cw = false;
      return enc->ccw_report_bitmask;
    }
  }
  // otherwise alternate
  else if (enc->last_pressed_is_cw){
    enc->last_pressed_is_cw = false;
    return enc->ccw_report_bitmask;
  }
  else{
    enc->last_pressed_is_cw = true;
    return enc->cw_report_bitmask;
  }
}

uint8_t enc_update(enc_t* enc){
  switch(enc->state){
    case ENC_PRESSED:
      if(HAL_GetTick() - enc->saved_ms < RELEASE_DELAY_MS){
        if(enc->last_pressed_is_cw) return enc->cw_report_bitmask;
        else return enc->ccw_report_bitmask;
      }
      else{
        if(enc->last_pressed_is_cw) enc->cw_sent++;
        else enc->ccw_sent++;
        enc->saved_ms = HAL_GetTick();
        enc->state = ENC_RELEASE_GAP;
        return 0;
      }
      break;
    case ENC_RELEASE_GAP:
      if(HAL_GetTick() - enc->saved_ms < RELEASE_DELAY_MS){
        return 0;
      }
      else if((enc->cw_sent == enc->cw_received) && (enc->ccw_sent == enc->ccw_received)){
        return 0;
      }
      else{
        enc->saved_ms = HAL_GetTick();
        enc->state = ENC_PRESSED;
        return select_cw_or_cww(enc);
      }
  }
}

void enc_isr(enc_t* enc){
  uint8_t now = HAL_GPIO_ReadPin(enc->clk_port, enc->clk_pin) << 1 | HAL_GPIO_ReadPin(enc->dt_port, enc->dt_pin);
  enc->subcount += enc_debounce_table[(enc->prev << 2) | (now)];
  if (now == 0b11 && enc->subcount != 4 && enc->subcount != -4){
      enc->subcount = 0; 
  }
  else if (now == 0b11 && enc->subcount == 4){
      enc->cw_received++;
      enc->subcount = 0;
  }
  else if (now == 0b11 && enc->subcount == -4){
      enc->ccw_received++;
      enc->subcount = 0;
  }
  enc->prev = now;
}