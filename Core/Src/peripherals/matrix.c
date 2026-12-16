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
  //debounce happens automatically with release gap
  switch(btn->state){
    case(BTN_PRESSED):
      if(HAL_GetTick() - btn->saved_ms < RELEASE_DELAY_MS){
        return btn->report_bitmask;
      }
      else{
        btn->state = BTN_IDLE;
        return btn->report_bitmask;
      }
    case(BTN_IDLE):
      HAL_GPIO_WritePin(btn->col_port, btn->col_pin, GPIO_PIN_SET);
      if (HAL_GPIO_ReadPin(btn->row_port, btn->row_pin) == GPIO_PIN_SET){
        btn->saved_ms = HAL_GetTick();
        btn->state = BTN_PRESSED;
        HAL_GPIO_WritePin(btn->col_port, btn->col_pin, GPIO_PIN_RESET);
        return btn->report_bitmask;
      }
      HAL_GPIO_WritePin(btn->col_port, btn->col_pin, GPIO_PIN_RESET);
      return 0;
  }
}

