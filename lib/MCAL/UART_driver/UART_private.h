#ifndef UART_PRIVATE_H
#define UART_PRIVATE_H
#include <stdint.h>


#define UART_ENABLE 1

typedef struct 
{
    uint32_t USART_SR;
    uint32_t USART_DR;
    uint32_t USART_BRR;
    uint32_t USART_CR1;
    uint32_t USART_CR2;
    uint32_t USART_CR3;
    uint32_t USART_GTPR;
}UART_REGS_t;



#define  TC 6

#define USART1_BASE_ADDRESS ((volatile UART_REGS_t*)(0x40011000))
#define USART6_BASE_ADDRESS ((volatile UART_REGS_t*)(0x40011400))
#define USART2_BASE_ADDRESS ((volatile UART_REGS_t*)(0x40004400))
//bits
#define OVER8 15
#define UE 13
#define M 12
#define PCE 10
#define PS 9
#define PEIE 8
#define TXEIE 7
#define TCIE 6
#define RXNEIE 5
#define TE 3
#define RE 2


#define STOP 12



#define DMAT 7
#define DMAR 6


#define PE 0
#define FE 1
#define NF 2
#define ORE 3
#define IDLE 4
#define RXNE 5
#define TC 6
#define TXE 7

static void UART_HANDLER();
 void USART6_IRQHandler();
 void USART1_IRQHandler();
 void USART2_IRQHandler();

static uint8_t UART_isTransmitEmpty(UART_UARTs_t uartnum);
static uint8_t UART_isReciveNotEmpty(UART_UARTs_t uartnum);
static uint8_t UART_writebyte(UART_UARTs_t uartnum,uint8_t byte);
static uint8_t UART_readbyte(UART_UARTs_t uartnum,uint8_t* byte);


#endif
