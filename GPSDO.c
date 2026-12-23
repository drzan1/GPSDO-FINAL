/* Includes */
#include "main.h"
#include <stdint.h>
#include <string.h>
#include <stdio.h>
#include <sys/_intsup.h>
#include "GPSDO.h"
/*#include "MCP4725.h"
#include "TIM13.h"*/
#include "stm32g051xx.h"
#include "stm32g0xx_hal.h"
#include "stm32g0xx_hal_gpio.h"
#include <stdlib.h>

//Change LED-s pins accordingly

//BlackPILL USER LED
#define LED_BTTN GPIOC
#define LED_BTTN_PIN GPIO_PIN_13

//Sattelites LEDS
#define LED_SAT1 GPIOB
#define LED_SAT1_PIN GPIO_PIN_2
#define LED_SAT2 GPIOB
#define LED_SAT2_PIN GPIO_PIN_0
#define LED_SAT3 GPIOA
#define LED_SAT3_PIN GPIO_PIN_7
#define LED_SAT4 GPIOB
#define LED_SAT4_PIN GPIO_PIN_1

//Locked LED
#define LED_LOCKED GPIOA
#define LED_LOCKED_PIN GPIO_PIN_0

#define BTTN1 GPIOB
#define BTTN1_PIN GPIO_PIN_5
#define BTTN2 GPIOB
#define BTTN2_PIN GPIO_PIN_6
#define BTTN3 GPIOB
#define BTTN3_PIN GPIO_PIN_7
#define BTTN4 GPIOB
#define BTTN4_PIN GPIO_PIN_8

#define OE1 GPIOB
#define OE1_PIN GPIO_PIN_13
#define OE2 GPIOB
#define OE2_PIN GPIO_PIN_14
#define OE3 GPIOC
#define OE3_PIN GPIO_PIN_6
#define OE4 GPIOB
#define OE4_PIN GPIO_PIN_15

extern IWDG_HandleTypeDef hiwdg;




void Initializations(void){
    //GPS
    char buff[101];
    int buff_len = 100;
    int end = 0;
    char gngga[100];
    int start = 0;
    //TIMER
    uint32_t overflow_count = 0;
    uint16_t cnt = 0;
    uint32_t total = 0;
    //DAC
    uint16_t voltage = 0;

    
    //TURN OFF ALL OF THE LEDS
    
}

void TEST_TERMINAL(void){

    HAL_GPIO_TogglePin(GPIOC, GPIO_PIN_13);
    const char msg[] = "Hej\n";

    //CDC_Transmit_FS((uint8_t*)msg, strlen(msg));

    HAL_Delay(500);

}

void TEST_TERMINAL_UART(UART_HandleTypeDef *uart2){

    HAL_GPIO_TogglePin(GPIOC, GPIO_PIN_3);
    const char msg[] = "UART TEST 123\r\n";

    HAL_UART_Transmit(uart2,(uint8_t *)msg, sizeof(msg) - 1, HAL_MAX_DELAY);

    HAL_Delay(2000);

}

void Receive_PureMessage(UART_HandleTypeDef *uart1, UART_HandleTypeDef *huart2, char *buff, uint16_t buff_len){
 memset(buff, 0, buff_len);
    HAL_UART_Receive_DMA(uart1, (uint8_t*)buff, buff_len);
//HAL_UART_RxCpltCallback(uart1);
//CDC_Transmit_FS((uint8_t*) buff, buff_len);
HAL_UART_Transmit(huart2, (uint8_t *)buff, buff_len, 1000);
HAL_Delay(1000);
}

int sentence = 0;
volatile uint8_t gngga_received = 0;
char last[6] = {0};
void Find_GNGGAMessage(UART_HandleTypeDef *uart1, UART_HandleTypeDef *huart2, char *buff, uint16_t buff_len, char *gngga, uint16_t end, uint16_t start){

    char newline = '\n';
    
    for(int i=0; i<buff_len-5;  i++){
        if (buff[i] == '$' && strncmp(&buff[i + 1], "GNGGA", 5) == 0) {
           sentence = 1;
           start = i;
            end = 0;
            HAL_IWDG_Refresh(&hiwdg);
            //CDC_Transmit_FS((uint8_t *)&newline, 1);
            //HAL_UART_Transmit(huart2, &newline, 1, 10);
            
        } //starting at $ and then buff[i+1], compare he next 5 characters, if they are "GNGGA"its my message
        } 

        if (start < buff_len && buff[start] == '\n')
{
    sentence = 0;
    start = 0;
    end = 0;
}

 if (strstr(gngga, "$GNGGA") != NULL)
        {
            HAL_IWDG_Refresh(&hiwdg); 
        }


        while (start < buff_len && buff[start] != '\n' && sentence == 1 && end < 99){
                gngga[end] = buff[start];
                sentence = 1;
                end++;
                start++;
                  
            }

//gngga[end] = '\0';

//WRITING GNGGA MESSAGE TO UART2

            //HAL_UART_Transmit(huart2, (uint8_t *)gngga, strlen(gngga), HAL_MAX_DELAY);
           //HAL_UART_Transmit(huart2, (uint8_t *)"\n", 1, 100);

char gps_copy[100];

memcpy(gps_copy, gngga, end + 1);
gps_copy[end + 1] = '\0';
            Satellites_IfFIX(gps_copy, end, huart2);
            //memset(gngga, 0, sizeof(gngga));
            end = 0;
            //memset(gngga, 0, 100);
            //memset(buff, 0, buff_len);
            if (buff[start] == '\n') {sentence = 0;}
            if (sentence == 0){memset(buff, 0, sizeof(buff)); HAL_UARTEx_ReceiveToIdle_DMA(uart1, buff, buff_len); }
            if (sentence == 1){HAL_IWDG_Refresh(&hiwdg);}
HAL_Delay(200);


            }


uint8_t gps_fix;
uint8_t gps_satellites;


void Satellites_IfFIX(char *gngga, uint16_t end, UART_HandleTypeDef *huart2)
{
    int field = 0;
    int start = 0;


    for (int j = 0; j <= end; j++)
    {
        if (gngga[j] == ',' || gngga[j] == '*')
        {
            if (field == 6)
            {
                gps_fix = gngga[start] - '0';
            }
            else if (field == 7)
            {
                gps_satellites =
                    (gngga[start] - '0') * 10 +
                    (gngga[start + 1] - '0');
                break;
            }

            field++;
            start = j + 1;
        }
    }

    // Print the extracted values FIX and SATTELITES for debugging

    
    char msh[100];

    sprintf(msh, "STM32,%d,%d,",
            gps_fix, gps_satellites);

    HAL_UART_Transmit(huart2, (uint8_t*)msh, strlen(msh), 1000);

                      

}

void GPS_FIX_LEDInterface(void)
{
    if (gps_fix == 1){

            //Change Pin accordingly
            
      HAL_GPIO_TogglePin(LED_LOCKED, LED_LOCKED_PIN);
    
        }

        else
{
    HAL_GPIO_WritePin(LED_LOCKED, LED_LOCKED_PIN, GPIO_PIN_RESET);
}

}

int last_toggle=0;
    void GPS_LEDInterface(void){

       
        switch (gps_satellites){

        case 0:
            // All LEDs OFF
            HAL_GPIO_WritePin(LED_SAT1, LED_SAT1_PIN, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(LED_SAT2, LED_SAT2_PIN, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(LED_SAT3, LED_SAT3_PIN, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(LED_SAT4, LED_SAT4_PIN, GPIO_PIN_RESET);
            break;

        case 1:
            // LED1 ON, others OFF
            HAL_GPIO_WritePin(LED_SAT1, LED_SAT1_PIN, 1);
            HAL_GPIO_WritePin(LED_SAT2, LED_SAT2_PIN, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(LED_SAT3, LED_SAT3_PIN, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(LED_SAT4, LED_SAT4_PIN, GPIO_PIN_RESET);
            break;

        case 2:
            // LED1 and LED2 ON
            HAL_GPIO_WritePin(LED_SAT1, LED_SAT1_PIN, 1);
            HAL_GPIO_WritePin(LED_SAT2, LED_SAT2_PIN, 1);
            HAL_GPIO_WritePin(LED_SAT3, LED_SAT3_PIN, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(LED_SAT4, LED_SAT4_PIN, GPIO_PIN_RESET);
            break;

        case 3:
            // LED1, LED2 and LED3 ON
            HAL_GPIO_WritePin(LED_SAT1, LED_SAT1_PIN, 1);
            HAL_GPIO_WritePin(LED_SAT2, LED_SAT2_PIN, 1);
            HAL_GPIO_WritePin(LED_SAT3, LED_SAT3_PIN, 1);
            HAL_GPIO_WritePin(LED_SAT4, LED_SAT4_PIN, GPIO_PIN_RESET);
            break;

        default:
            // LED1, LED2, LED3 and LED4 ON
            HAL_GPIO_WritePin(LED_SAT1, LED_SAT1_PIN, 1);
            HAL_GPIO_WritePin(LED_SAT2, LED_SAT2_PIN, 1);
            HAL_GPIO_WritePin(LED_SAT3, LED_SAT3_PIN, 1);
            HAL_GPIO_WritePin(LED_SAT4, LED_SAT4_PIN, 1);
            // Covers 4 or more satellites
            break;
    }
    }

void Button_LEDInterface(void){

    if (//HAL_GPIO_ReadPin(BTTN1, BTTN1_PIN) == 1 */||
    //HAL_GPIO_ReadPin(BTTN2, BTTN2_PIN) == 1 ||
    HAL_GPIO_ReadPin(BTTN3, BTTN3_PIN) == 1 
    // ||HAL_GPIO_ReadPin(BTTN4, BTTN4_PIN) == 1
    )
{
    HAL_GPIO_WritePin(LED_BTTN, LED_BTTN_PIN, GPIO_PIN_RESET);
}
else
{
    HAL_GPIO_WritePin(LED_BTTN, LED_BTTN_PIN, GPIO_PIN_SET);
}

}

void LOWFrequencyOutput(void){
    static uint32_t timer_start = 0;
static uint8_t step = 0;

if (HAL_GetTick() - timer_start >= 10000)  // 10 seconds
{
    timer_start = HAL_GetTick();

    // Turn all outputs OFF
    HAL_GPIO_WritePin(OE1, OE1_PIN, GPIO_PIN_SET);
    HAL_GPIO_WritePin(OE2, OE2_PIN, GPIO_PIN_SET);
    HAL_GPIO_WritePin(OE3, OE3_PIN, GPIO_PIN_SET);
    HAL_GPIO_WritePin(OE4, OE4_PIN, GPIO_PIN_SET);

    // Turn ON only the selected output
    switch (step)
    {
        case 0:
            HAL_GPIO_WritePin(OE1, OE1_PIN, GPIO_PIN_RESET);
            break;

        case 1:
            HAL_GPIO_WritePin(OE2, OE2_PIN, GPIO_PIN_RESET);
            break;

        case 2:
            HAL_GPIO_WritePin(OE3, OE3_PIN, GPIO_PIN_RESET);
            break;

        case 3:
            HAL_GPIO_WritePin(OE4, OE4_PIN, GPIO_PIN_RESET);
            break;
    }

    step = (step + 1) % 4;
}
}