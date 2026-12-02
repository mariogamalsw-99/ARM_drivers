#include "UART.h"
#include "UART_cfg.h"

const UART_cfg_t UART_cfg[NUM_OF_UARTs] =
    {
        [MAIN_UART] = {
            .uartx = UART_1,
            .sampling = UART_OVERSAMPLING_16,
            .wordLength = UART_WORDLENGTH_8_BIT_DATA,
            .parityControl = UART_PARITY_ENABLED,
            .paritySelection = UART_ODD_PARITY,
            .stopBit = UART_1_STOP_BIT,
            .DMATransmiter = UART_DMA_TRANSMITER_DISABLED,
            .DMAReciver = UART_DMA_RECEIVER_DISABLED,
            .baudrate=9600,
            .TXEI=UART_TXE_INTERRUPT_ENABLED,
            .RXNEI=UART_RXNE_INTERRUPT_ENABLED
        }};