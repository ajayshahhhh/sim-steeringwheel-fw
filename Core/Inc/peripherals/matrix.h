/**
  ******************************************************************************
  * @file           : matrix.h
  * @author         : Ajay Shah
  * @brief          : button matrix struct and updating logic here
  ******************************************************************************
***/
#ifndef MATRIX_H
#define MATRIX_H

#include "config.h"

typedef enum{
  BTN_PRESSED,
  BTN_IDLE  
} btn_state_t;

typedef struct{
  // config
  uint16_t col_pin;
  GPIO_TypeDef* col_port;
  uint16_t row_pin;
  GPIO_TypeDef* row_port;
  uint16_t report_bitmask;
  
  // update
  uint32_t saved_ms;
  btn_state_t state;
  
} matrix_btn_t;

uint16_t btn_update(matrix_btn_t* btn);
void btn_init(matrix_btn_t* btn, GPIO_TypeDef* col_port, uint16_t col_pin, GPIO_TypeDef* row_port,
              uint16_t row_pin, uint16_t report_bitmask);
#endif