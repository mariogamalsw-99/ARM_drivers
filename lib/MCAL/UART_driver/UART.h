#ifndef UART_H
#define UART_H
#include "UART_cfg.h"
#include <stdint.h>


typedef struct 
{
    uint8_t* buff;
    uint32_t size;
}UART_Buff_t;


typedef enum      
{
    UART_1,
    UART_2,
    UART_6,
}UART_t;           

typedef enum
{
    UART_OVERSAMPLING_16,
    UART_OVERSAMPLING_8,
} UART_OverSampling_t;
typedef enum
{
    UART_WORDLENGTH_8_BIT_DATA,
    UART_WORDLENGTH_9_BIT_DATA,
} UART_WordLength_t;
typedef enum
{
    UART_PARITY_DISENABLED,
    UART_PARITY_ENABLED,
} UART_ParityControl_t;
typedef enum
{
    UART_EVEN_PARITY,
    UART_ODD_PARITY,
} UART_ParitySelection_t;
typedef enum
{
    UART_1_STOP_BIT,
    UART_HALF_STOP_BIT,
    UART_2_STOP_BIT,
    UART_1_AND_HALF_STOP_BIT,
} UART_StopBit_t;
typedef enum
{
    UART_DMA_TRANSMITER_DISABLED,
    UART_DMA_TRANSMITER_ENABLED,
} UART_DMATransmiter_t;
typedef enum
{
    UART_DMA_RECEIVER_DISABLED,
    UART_DMA_RECEIVER_ENABLED,
} UART_DMAReceiver_t;
typedef enum
{
    UART_TC_INTERRUPT_DISABLED,
    UART_TC_INTERRUPT_ENABLED,
} UART_TCInterrupt_t;
typedef enum
{
    UART_TXE_INTERRUPT_DISABLED,
    UART_TXE_INTERRUPT_ENABLED,
} UART_TXEInterrupt_t;
typedef enum
{
    UART_RXNE_INTERRUPT_DISABLED,
    UART_RXNE_INTERRUPT_ENABLED,
} UART_RXNEInterrupt_t;



typedef struct 
{
    UART_t uartx;
    UART_OverSampling_t sampling;
    UART_WordLength_t wordLength;
    UART_ParityControl_t parityControl;
    UART_ParitySelection_t paritySelection;
    UART_StopBit_t stopBit;
    UART_DMATransmiter_t DMATransmiter;
    UART_DMAReceiver_t DMAReciver;
    UART_RXNEInterrupt_t RXNEI;
    UART_TXEInterrupt_t TXEI;
    UART_TCInterrupt_t TCI;
    uint32_t baudrate;
}UART_cfg_t;


typedef enum
{
    UART_ERR,
    UART_OK,
    UART_WriteBuffer_finished,
    UART_ReadBuffer_finished,
} UART_enuErrCode_t;




typedef void(*UART_callBack_t)(UART_enuErrCode_t);

UART_enuErrCode_t UART_enuInit();
UART_enuErrCode_t UART_enuSendBuffer(UART_UARTs_t uartnum, UART_Buff_t *buff);
UART_enuErrCode_t UART_enuSendByte(UART_UARTs_t uartnum, uint8_t byte);
UART_enuErrCode_t UART_enuReciveBuffer(UART_UARTs_t uartnum, UART_Buff_t *buff);
UART_enuErrCode_t UART_enuReceiveByte(UART_UARTs_t uartnum, uint8_t *byte);
UART_enuErrCode_t UART_enuSetCallbackFunction(UART_UARTs_t uartnum,UART_callBack_t cbf);

#endif