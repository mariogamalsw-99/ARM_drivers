#include "UART.h"
#include "UART_cfg.h"
#include "UART_private.h"
#include "GPIO_driver/gpio.h"
#include "RCC_driver/rcc.h"
#include "NVIC_driver/nvic.h"
#include "bitwise_ops.h"
#define BUFFERS_QUEUE_SIZE 10

static UART_callBack_t glob_funcptrUARTCallBack[NUM_OF_UARTs] = {0};
const extern UART_cfg_t UART_cfg[];
static UART_Buff_t *UART_Buffers_Write[NUM_OF_UARTs] = {0};
static UART_Buff_t *UART_Buffers_Read[NUM_OF_UARTs] = {0};
static uint32_t UART_Buffers_WriteIndex[NUM_OF_UARTs] = {0};
static uint32_t UART_Buffers_ReadIndex[NUM_OF_UARTs] = {0};

UART_enuErrCode_t UART_enuInit()
{
    for (int i = 0; i < NUM_OF_UARTs; i++)
    {
        /// enable uart
        /// configure uart
        volatile UART_REGS_t *myuartReg;
        switch (UART_cfg[i].uartx)
        {
        case UART_1:
            myuartReg = USART1_BASE_ADDRESS;
            break;

        case UART_2:
            myuartReg = USART2_BASE_ADDRESS;
            break;

        case UART_6:
            myuartReg = USART6_BASE_ADDRESS;
            break;
        }
        uint32_t tempRegVal = 0;
        tempRegVal |= (UART_cfg[i].sampling << OVER8) | (UART_ENABLE << UE) | (UART_cfg[i].wordLength << M) | (UART_cfg[i].parityControl << PCE) | (UART_cfg[i].paritySelection << PS) |
                      (UART_cfg[i].TXEI << TXEIE) | (UART_cfg[i].TCI << TCIE) | (UART_cfg[i].RXNEI << RXNEIE) | (UART_ENABLE << TE) | (UART_ENABLE << RE);
        myuartReg->USART_CR1 = 0;
        myuartReg->USART_CR1 |= tempRegVal;
        tempRegVal = 0;
        tempRegVal |= (UART_cfg[i].stopBit << STOP);
        myuartReg->USART_CR2 = 0;
        myuartReg->USART_CR2 |= tempRegVal;
        tempRegVal = 0;
        tempRegVal |= (UART_cfg[i].DMAReciver << DMAR) | (UART_cfg[i].DMATransmiter << DMAT);
        myuartReg->USART_CR3 = 0;
        myuartReg->USART_CR3 |= tempRegVal;

        // abudRate
        tempRegVal = 0;
        // get its bus frequancy;
        uint32_t freqClk = 0;
        switch (UART_cfg[i].uartx)
        {
        case UART_1:
        case UART_6:
            freqClk = RCC_GetBusClkFreq(APB2_BUS);
            break;
        case UART_2:
            freqClk = RCC_GetBusClkFreq(APB1_BUS);
            break;
        }
        uint32_t USARTDIV_Mantissa;
        uint32_t USARTDIV_Fractionn;
        switch (UART_cfg[i].sampling)
        {
        case UART_OVERSAMPLING_16:
            USARTDIV_Mantissa = freqClk / (8 * (2 - UART_cfg[i].sampling) * UART_cfg[i].baudrate);
            USARTDIV_Fractionn = (freqClk * 100) / (8 * (2 - UART_cfg[i].sampling) * UART_cfg[i].baudrate);
            USARTDIV_Fractionn %= 100;
            USARTDIV_Fractionn = (USARTDIV_Fractionn * 16) / 100;

            break;
        case UART_OVERSAMPLING_8:
            USARTDIV_Mantissa = freqClk / (8 * (2 - UART_cfg[i].sampling) * UART_cfg[i].baudrate);
            USARTDIV_Fractionn = (freqClk * 100) / (8 * (2 - UART_cfg[i].sampling) * UART_cfg[i].baudrate);
            USARTDIV_Fractionn %= 100;
            USARTDIV_Fractionn = (USARTDIV_Fractionn * 8) / 100;
            break;
        }
        tempRegVal = (USARTDIV_Mantissa << 4) | (USARTDIV_Fractionn);
        myuartReg->USART_BRR = 0;
        myuartReg->USART_BRR |= tempRegVal;
    }
    return UART_OK;
}
UART_enuErrCode_t UART_enuSendBuffer(UART_UARTs_t uartnum, UART_Buff_t *buff)
{
    if (UART_Buffers_Write[uartnum] != 0)
        return UART_ERR;
    else
    {
        UART_Buffers_Write[uartnum] = buff;
        return UART_OK;
    }
}
UART_enuErrCode_t UART_enuSendByte(UART_UARTs_t uartnum, uint8_t byte)
{
    if (UART_Buffers_Write[uartnum] == 0 && UART_isTransmitEmpty(uartnum))
    {
        UART_writebyte(uartnum, byte);
        return UART_OK;
    }
    return UART_ERR;
}
UART_enuErrCode_t UART_enuReciveBuffer(UART_UARTs_t uartnum, UART_Buff_t *buff)
{
    if (UART_Buffers_Read[uartnum] != 0)
        return UART_ERR;
    else
    {
        //clear buff
        int temp;
        UART_readbyte(UART_1, temp);
        UART_Buffers_Read[uartnum] = buff;
        return UART_OK;
    }
}
UART_enuErrCode_t UART_enuReceiveByte(UART_UARTs_t uartnum, uint8_t *byte)
{
    if (UART_Buffers_Read[uartnum] == 0 && UART_isReciveNotEmpty(uartnum))
    {
        UART_readbyte(uartnum, byte);
        return UART_OK;
    }
    return UART_ERR;
}
UART_enuErrCode_t UART_enuSetCallbackFunction(UART_UARTs_t uartnum, UART_callBack_t cbf)
{
    UART_enuErrCode_t Loc_enuRetStatus = UART_ERR;
    if (glob_funcptrUARTCallBack[UART_cfg[uartnum].uartx] == 0)
    {
        glob_funcptrUARTCallBack[UART_cfg[uartnum].uartx] = cbf;
        Loc_enuRetStatus = UART_OK;
    }
    else
    {
        Loc_enuRetStatus = UART_ERR;
    }
    return Loc_enuRetStatus;
}

void USART6_IRQHandler()
{
}
void USART1_IRQHandler()
{
    uint32_t UART1_wrietIndex = UART_Buffers_WriteIndex[UART_1];
    if (UART_isTransmitEmpty(UART_1))
    {
        if (UART_Buffers_Write[UART_1] && UART1_wrietIndex < UART_Buffers_Write[UART_1]->size)
        {
            UART_writebyte(UART_1, UART_Buffers_Write[UART_1]->buff[UART1_wrietIndex]);
            UART1_wrietIndex++;
            if (UART1_wrietIndex == UART_Buffers_Write[UART_1]->size)
            {
                // reset buffer and index
                UART_Buffers_WriteIndex[UART_1] = 0;
                UART_Buffers_Write[UART_1] = 0;
                // notify user
                if (glob_funcptrUARTCallBack[UART_1] != 0)
                {
                    glob_funcptrUARTCallBack[UART_1](UART_WriteBuffer_finished);
                }
            }
            else
            {
                UART_Buffers_WriteIndex[UART_1]=UART1_wrietIndex;
            }
        }
    }

    uint32_t UART1_readIndex = UART_Buffers_ReadIndex[UART_1];
    if (UART_Buffers_Read[UART_1] && UART_isReciveNotEmpty(UART_1) && UART1_readIndex < UART_Buffers_Read[UART_1]->size)
    {
        UART_readbyte(UART_1, (UART_Buffers_Read[UART_1]->buff) + UART1_readIndex);
        UART1_readIndex++;
        if (UART1_readIndex == UART_Buffers_Read[UART_1]->size)
        {
            // reset buffer and index
            UART_Buffers_ReadIndex[UART_1] = 0;
            UART_Buffers_Read[UART_1] = 0;
            // notify user
            if (glob_funcptrUARTCallBack[UART_1] != 0)
            {
                glob_funcptrUARTCallBack[UART_1](UART_ReadBuffer_finished);
            }
        }
        else
        {
             UART_Buffers_ReadIndex[UART_1]= UART1_readIndex ;
        }
    }
    CLEAR_BIT(USART1_BASE_ADDRESS->USART_SR, TC);
}
void USART2_IRQHandler()
{
}

static uint8_t UART_isTransmitEmpty(UART_UARTs_t uartnum)
{
    uint8_t ret = 0;
    switch (UART_cfg[uartnum].uartx)
    {
    case UART_1:
        ret = GET_BIT(USART1_BASE_ADDRESS->USART_SR, TXE);
        break;

    case UART_2:
        ret = GET_BIT(USART2_BASE_ADDRESS->USART_SR, TXE);
        break;

    case UART_6:
        ret = GET_BIT(USART6_BASE_ADDRESS->USART_SR, TXE);
        break;
    }
    return ret;
}
static uint8_t UART_isReciveNotEmpty(UART_UARTs_t uartnum)
{
    uint8_t ret;
    switch (UART_cfg[uartnum].uartx)
    {
    case UART_1:
        ret = GET_BIT(USART1_BASE_ADDRESS->USART_SR, RXNE);
        break;

    case UART_2:
        ret = GET_BIT(USART2_BASE_ADDRESS->USART_SR, RXNE);
        break;

    case UART_6:
        ret = GET_BIT(USART6_BASE_ADDRESS->USART_SR, RXNE);
        break;
    }
    return ret;
}
static uint8_t UART_writebyte(UART_UARTs_t uartnum, uint8_t byte)
{
    switch (UART_cfg[uartnum].uartx)
    {
    case UART_1:
        USART1_BASE_ADDRESS->USART_DR = byte;
        break;

    case UART_2:
        USART2_BASE_ADDRESS->USART_DR = byte;
        break;

    case UART_6:
        USART6_BASE_ADDRESS->USART_DR = byte;
        break;
    }
}
static uint8_t UART_readbyte(UART_UARTs_t uartnum, uint8_t *byte)
{
    switch (UART_cfg[uartnum].uartx)
    {
    case UART_1:
        *byte = USART1_BASE_ADDRESS->USART_DR;
        break;

    case UART_2:
        *byte = USART2_BASE_ADDRESS->USART_DR;
        break;

    case UART_6:
        *byte = USART6_BASE_ADDRESS->USART_DR;
        break;
    }
}