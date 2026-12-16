/**
  ******************************************************************************
  * @file           : matrix.c
  * @author         : Ajay Shah
  * @brief          : button matrix struct and updating logic here
  ******************************************************************************
***/

#include "main.h"
#include "stm32f4xx_hal.h"
#include "stm32f4xx_hal_gpio.h"
#include "peripherals/matrix.h"

uint16_t btn_update(matrix_btn_t* btn){
  switch(btn->state){
    case(BTN_PRESSED):
      if(btn->saved_ms - HAL_GetTick() < DEBOUNCE_MS){
        return btn->report_bitmask;
      } 
      else{
        btn->state = BTN_IDLE;
        btn->saved_ms = HAL_GetTick();
        return 0;
      }
    case(BTN_IDLE):
      if(btn->saved_ms - HAL_GetTick() < DEBOUNCE_MS){
        return 0;
      } 
      else{
        btn->state = BTN_PRESSED;
        btn->saved_ms = HAL_GetTick();
        return btn->report_bitmask;;
      }
  }
}

void btn_init(matrix_btn_t* btn, GPIO_TypeDef* col_port, uint16_t col_pin, GPIO_TypeDef* row_port,
              uint16_t row_pin, uint16_t report_bitmask){
  //config
  btn->col_port = col_port;
  btn->col_pin = col_pin;
  btn->row_port = row_port;
  btn->row_pin = row_pin;
  btn->report_bitmask = report_bitmask;

  // update
  btn->saved_ms = 0;
  btn->state = BTN_IDLE;
}

