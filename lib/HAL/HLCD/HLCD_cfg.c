#include "HLCD.h"
#include "HLCD_cfg.h"

const HLCD_LCD_cfg_t HLCD_cfg[NUM_OF_LCDS] =
    {
        //**USER LEDS configuration code start here**//
        [MAIN_LCD] = {
            .dispState = HLCD_DISPLAY_ON,
            .cursorState = HLCD_DISPLAY_CURSOR,
            .blinkState = HIDE_NO_BLINK,
            .shiftState = HLCD_ENTIRE_DISLAY_SHIFTS_LEFT_CURSOR_FOLLOW,
            .dataLength = HLCD_8_BIT_DATA_LENGTH,
            .lineDisplay = HLCD_2_LINE_DIPLAY,
            .charFont = HLCD_5X8_CHAR_FONT,
            .RS_Pin = GPIO_PIN0,
            .RW_Pin = GPIO_PIN1,
            .E_Pin = GPIO_PIN2,
            .DB0_Pin = GPIO_PIN0,
            .DB1_Pin = GPIO_PIN1,
            .DB2_Pin = GPIO_PIN2,
            .DB3_Pin = GPIO_PIN3,
            .DB4_Pin = GPIO_PIN4,
            .DB5_Pin = GPIO_PIN5,
            .DB6_Pin = GPIO_PIN6,
            .DB7_Pin = GPIO_PIN7,
            .RS_Port = GPIO_PORT_B,
            .RW_Port = GPIO_PORT_B,
            .E_Port = GPIO_PORT_B,
            .DB0_Port = GPIO_PORT_A,
            .DB1_Port = GPIO_PORT_A,
            .DB2_Port = GPIO_PORT_A,
            .DB3_Port = GPIO_PORT_A,
            .DB4_Port = GPIO_PORT_A,
            .DB5_Port = GPIO_PORT_A,
            .DB6_Port = GPIO_PORT_A,
            .DB7_Port = GPIO_PORT_A,
        }

        //**USER LEDS configuration code end here**//
};