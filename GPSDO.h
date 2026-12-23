#ifndef __GPSDO_H
#define __GPSDO_H

#include "stm32g0xx_hal.h"
#include <sys/_intsup.h>

#define LED_USER GPIOC
#define LED_USER_PIN GPIO_PIN_13
#define LED_SAT1 GPIOC
#define LED_SAT1_PIN GPIO_PIN_11
#define LED_SAT2 GPIOC
#define LED_SAT2_PIN GPIO_PIN_10
#define LED_SAT3 GPIOC
#define LED_SAT3_PIN GPIO_PIN_9
#define LED_SAT4 GPIOC
#define LED_SAT4_PIN GPIO_PIN_7
#define LED_LOCKED GPIOC
#define LED_LOCKED_PIN GPIO_PIN_7

void Initializations(void);
void TEST_TERMINAL(void);
void TEST_TERMINAL_UART(UART_HandleTypeDef *uart2);
void Receive_PureMessage(UART_HandleTypeDef *uart1, UART_HandleTypeDef *huart2, char *buff, uint16_t buff_len);
void Find_GNGGAMessage(UART_HandleTypeDef *uart1, UART_HandleTypeDef *huart2, char *buff, uint16_t buff_len, char *gngga, uint16_t end, uint16_t start);
//void Find_GNGGAMessage(UART_HandleTypeDef *huart2,uint8_t *buff,uint16_t buff_len,char *gngga,uint16_t gngga_size);
void Satellites_IfFIX(char *gngga, uint16_t end, UART_HandleTypeDef *huart2);
void GPS_FIX_LEDInterface(void);
void GPS_LEDInterface(void);
void Calibration(void);
void Button_LEDInterface(void);
void LOWFrequencyOutput(void);

#endif
