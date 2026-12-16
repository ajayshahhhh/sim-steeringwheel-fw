/**
  ******************************************************************************
  * @file           : fw.h
  * @author         : Ajay Shah
  * @brief          : Header for fw.c file.
  *                   Firmware defines stored here
  ******************************************************************************
  */

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin);

void fw_init(void);
void fw_loop(void);



/* DEFINES */

// rotenc1 defs
#define ENC1_CW   (1 << 0)   // bit 0 → Button 1
#define ENC1_CCW  (1 << 1)   // bit 1 → Button 2

// rotenc2 defs
#define ENC2_CW   (1 << 2)   // bit 2 → Button 3
#define ENC2_CCW  (1 << 3)   // bit 3 → Button 4

// button defs
#define BTMTX_NUM_COLS 4
#define BTMTX_NUM_ROWS 1

#define BTN1      (1 << 4)   // bit 4 → Button 5
#define BTN2      (1 << 5)   // bit 5 → Button 6
#define BTN3      (1 << 6)   // bit 6 → Button 7
#define BTN4      (1 << 7)   // bit 7 → Button 8

