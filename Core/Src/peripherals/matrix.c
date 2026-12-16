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
  // if pressed, then hold press for RELEASE_DELAY_MS. if its still pressed, then reset timer
  // two problems, delay in sending data over HAL, and debounce. delay in sending data is larger, so we cna use that i think
  // and not worry abt debounce
  switch(btn->state){
    case(BTN_PRESSED):
      if(btn->saved_ms - HAL_GetTick() < RELEASE_DELAY_MS){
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


/*





*/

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

