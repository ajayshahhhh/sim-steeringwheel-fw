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
#define BTMTX_NUM_ROWS 3
// row 1
#define BTN1      (1 << 4)   // bit 4  → Button 5
#define BTN2      (1 << 5)   // bit 5  → Button 6
#define BTN3      (1 << 6)   // bit 6  → Button 7
#define BTN4      (1 << 7)   // bit 7  → Button 8
// row 2
#define BTN5      (1 << 8)   // bit 8  → Button 9
#define BTN6      (1 << 9)   // bit 9  → Button 10
#define BTN7      (1 << 10)  // bit 10 → Button 11
#define BTN8      (1 << 11)  // bit 11 → Button 12
// row 3
#define BTN9      (1 << 12)  // bit 12 → Button 13
#define BTN10     (1 << 13)  // bit 13 → Button 14
#define BTN11     (1 << 14)  // bit 14 → Button 15
#define BTN12     (1 << 15)  // bit 15 → Button 16

