/**
  ******************************************************************************
  * @file           : enc.h
  * @author         : Ajay Shah
  * @brief          : ROTENC struct and updating logic here
  ******************************************************************************
***/
#ifndef ENC_H
#define ENC_H

#include <stdbool.h>

#define RELEASE_DELAY_MS 30

/*** Start Private Typedefs ***/
typedef enum{
  ENC_PRESSED,
  ENC_RELEASE_GAP  
} enc_state_t;

typedef struct{
  // config
  uint16_t clk_pin;
  GPIO_TypeDef* clk_port;
  uint16_t dt_pin;
  GPIO_TypeDef* dt_port;
  uint8_t cw_report_bitmask;
  uint8_t ccw_report_bitmask;
  
  // update
  enc_state_t state;
  bool last_pressed_is_cw;
  uint32_t saved_ms;
  uint32_t cw_sent;
  uint32_t ccw_sent;
  
  // isr
  volatile uint32_t cw_received;
  volatile uint32_t ccw_received;
  uint8_t prev;
  int8_t subcount;
} enc_t;
/*** End Private Typedefs ***/

/*** Start Private Variables ***/
static const int8_t enc_debounce_table[16] = {
                    /* now = 00  now = 01  now = 10  now = 11 */
  /* prev = 00 */ 0,   -1,    +1,   0,
  /* prev = 01 */+1,    0,     0,  -1,
  /* prev = 10 */-1,    0,    0, +1,
  /* prev = 11 */0,  +1,   -1,  0
  };
/*** End Private Variables ***/



void enc_isr(enc_t* enc);

uint8_t enc_update(enc_t* enc);

#endif