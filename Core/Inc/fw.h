/**
  ******************************************************************************
  * @file           : fw.h
  * @author         : Ajay Shah
  * @brief          : Header for fw.c file.
  *                   Firmware defines stored here
  ******************************************************************************
  */
#include "main.h"
#include "usb_device.h"


void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin);

void fw_init(void);
void fw_loop(void);



/* DEFINES */
// Rotational Encoder 1 Defs
#define ENC1_CW   (1 << 0)   // bit 0 → Button 1
#define ENC1_CCW  (1 << 1)   // bit 1 → Button 2

// Rotational Encoder 2 Defs
#define ENC2_CW   (1 << 2)   // bit 2 → Button 3
#define ENC2_CCW  (1 << 3)   // bit 3 → Button 4



/* Private Variables*/
// Rotational Encoder 1 PVs
volatile uint32_t enc1_cw_received = 0;
volatile uint32_t enc1_ccw_received = 0;
volatile uint32_t enc1_cw_sent = 0;
volatile uint32_t enc1_ccw_sent = 0;

// Rotational Encoder 2 PVs
volatile uint32_t enc2_cw_received = 0;
volatile uint32_t enc2_ccw_received = 0;
volatile uint32_t enc2_cw_sent = 0;
volatile uint32_t enc2_ccw_sent = 0;

// output
static volatile uint8_t report = 0x00;