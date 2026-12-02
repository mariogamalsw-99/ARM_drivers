#include <stdio.h>
#include "../lib/MCAL/RCC_driver/rcc.h"
// #include "../lib/MCAL/GPIO_driver/gpio.h"
#include "../lib/MCAL/SYSTICK_driver/systick.h"
#include "../lib/HAL/HLED/HLED.h"
#include "bitwise_ops.h"
#include "NVIC_driver/nvic.h"
#include "SCHED/SCHED.h"
#include "HSwitch/HSwitch.h"
#include "HLCD/HLCD.h"
#include "UART_driver/UART.h"
// #define Cport *((uint32_t *)(0x40020814UL))
// register uint32_t myvar  asm("r7") ;
// __attribute__ ((section(".mysection"),used)) volatile uint64_t blabla3 = 77;
// extern u_int32_t _smysection[];
// extern u_int32_t _emysection[];
// volatile uint8_t blabla4;
// volatile uint8_t blabla5;
// volatile uint8_t blabla6;
// volatile uint8_t blabla7;
// volatile uint64_t blabla;
// volatile uint32_t blabla2;
#define NO_ACTION_TIMEOUT 160 // 4sec 4000ms/25ms
uint8_t writebuff[20];
UART_Buff_t Wbuffer = {.buff = writebuff, .size = sizeof("Hello.")};
uint8_t readbuff[20];
UART_Buff_t Rbuffer = {.buff = readbuff, .size = sizeof("Hello.")};
void echoChar()
{
    // static uint8_t i = 0;
    // static uint8_t mych;
    //   i++;

    // if (UART_enuReceiveByte(MAIN_UART, &mych) == UART_OK)
    //     {
    //         UART_enuSendBuffer(MAIN_UART,&Wbuffer);
    //     }
}
void ResendBuffer(UART_enuErrCode_t status)
{
    if (status == UART_WriteBuffer_finished)
    {
        UART_enuReciveBuffer(MAIN_UART, &Rbuffer);

    }
    if (status == UART_ReadBuffer_finished)
    {
        // copy from receive to wirthe
        for(int i=0 ;i<Wbuffer.size;i++)
        {
            Wbuffer.buff[i]=Rbuffer.buff[i];
        }
        UART_enuSendBuffer(MAIN_UART, &Wbuffer);
    }
}

SCHED_Runnable_t swapCahrTask = {
    .cyclicTimems = 100,
    .delayms = 2000,
    .func = echoChar,
    .priority = 1};
;
int main()
{
    // HLED_enuInitLED();
    // HSwitch_enuInitSwitches(1);
    // HLCD_init(7);
    // // HLCD_moveCursor(MAIN_LCD,HLCD_LINE_1,1);
    // HLCD_writeString(MAIN_LCD, "Hello ITI.Mario ");
    // HLCD_SetCustomChar(MAIN_LCD, 1, stickMan, 8);
    // HLCD_moveCursor(MAIN_LCD, HLCD_LINE_2, 0);

    // HLCD_writeChar(MAIN_LCD, 0x1);
    // HLCD_writeChar(MAIN_LCD, 0x0);

    // // HLCD_writeString(MAIN_LCD,"Mario");
    SCHED_init();

    RCC_CntrlPeripheralClck(PERIPHERAL_AHB1_GPIOA, PERIPHERAL_ENABLED);
    GPIO_enuPinCfgMode(GPIO_PORT_A, GPIO_PIN9, GPIO_ALTERNATE_FUNCTION);
    GPIO_enuPinCfgMode(GPIO_PORT_A, GPIO_PIN10, GPIO_ALTERNATE_FUNCTION);
    GPIO_enuPinCfgSpeed(GPIO_PORT_A, GPIO_PIN9, GPIO_VERY_HIGH_SPEED_OUTPUT);
    GPIO_enuPinCfgSpeed(GPIO_PORT_A, GPIO_PIN10, GPIO_VERY_HIGH_SPEED_OUTPUT);
    GPIO_enuPinCfgAlternativeFunc(GPIO_PORT_A, GPIO_PIN9, GPIO_AF7);
    GPIO_enuPinCfgAlternativeFunc(GPIO_PORT_A, GPIO_PIN10, GPIO_AF7);
    RCC_CntrlPeripheralClck(PERIPHERAL_APB2_USART1, PERIPHERAL_ENABLED);
    UART_enuInit();
    UART_enuSendByte(MAIN_UART, 'M');
    UART_enuSetCallbackFunction(MAIN_UART, ResendBuffer);
    UART_enuSendBuffer(MAIN_UART, &Wbuffer);
    NVIC_EnableIRQ(NVIC_IRQn_USART1);
    // NVIC_RequestSWInterrupt(NVIC_IRQn_USART1);
    SCHED_registerRunnable(&swapCahrTask);
    // SCHED_registerRunnable(&LedsTask);
    // SCHED_registerRunnable(&ControlSwitchesTask);

    SCHED_start();
    // SysTick_setCallBack(LED_Dimming_task);
    // SysTick_NotifyOnmicros(500);
    // SysTick_Start();
    while (1)
    {

        // SysTick_Delay_micro(500); // repeat every 0.5ms
        // num = 0;
        // GPIO_enuPinRead(GPIO_PORT_B, 13, sw);
        // GPIO_enuPinRead(GPIO_PORT_B, 14, sw + 1);
        // GPIO_enuPinRead(GPIO_PORT_B, 15, sw + 2);

        // for (int j = 0; j < 3; j++)
        // {
        //     leds[j] = 0;
        //     if (sw[j] == sw_prev[j] && sw[j] == 1)
        //     {
        //         leds[j] = 1;
        //     }
        //     sw_prev[j] = sw[j];
        // }

        // for (int i = 0; i < 8; i++)
        // {
        //     gpio_status = GPIO_enuPinWrite(GPIO_PORT_B, i, GPIO_DIGITAL_OUTPUT_LOW);
        // }
        // for (int i = 0; i < 3; i++)
        // {
        //     if (leds[i])
        //     {

        //         gpio_status = GPIO_enuPinWrite(GPIO_PORT_B, i, GPIO_DIGITAL_OUTPUT_HIGH);
        //         gpio_status = GPIO_enuPinWrite(GPIO_PORT_B,5-i, GPIO_DIGITAL_OUTPUT_HIGH);
        //     }
        // }
        // x = 1;
        // while (x < 0x2fffff)
        // {
        //     x++;
        // }
    }
}