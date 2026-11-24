#ifndef HLCD_H
#define HLCD_H
#include "GPIO_driver/gpio.h"
#include <stdint.h>
#include "HLCD_cfg.h"
typedef enum
{
    HLCD_DISPLAY_OFF,
    HLCD_DISPLAY_ON
} HLCD_enuDisplyState_t;
typedef enum
{
    HLCD_HIDE_CURSOR,
    HLCD_DISPLAY_CURSOR,
} HLCD_enuCursorState_t;
typedef enum
{
    HIDE_NO_BLINK,
    HLCD_BLINK,
} HLCD_enuBlinkState_t;
typedef enum
{
    HLCD_CURSOR_SHIFTS_LEFT,
    HLCD_CURSOR_SHIFTS_RIGHT,
    HLCD_ENTIRE_DISLAY_SHIFTS_LEFT_CURSOR_FOLLOW,
    HLCD_ENTIRE_DISLAY_SHIFTS_RIGHT_CURSOR_FOLLOW
} HLCD_enuShiftState_t;

typedef enum
{
    HLCD_4_BIT_DATA_LENGTH=4,
    HLCD_8_BIT_DATA_LENGTH=0,

} HLCD_enuDataLength_t;
typedef enum
{
    HLCD_1_LINE_DIPLAY,
    HLCD_2_LINE_DIPLAY,
} HLCD_enuLineDisplay_t;
typedef enum
{
    HLCD_5X8_CHAR_FONT,
    HLCD_5X10_CHAR_FONT,
} HLCD_enuCharFont_t;
typedef struct
{
    // flags pins
    GPIO_enuPin_t RS_Pin;
    GPIO_enuPort_t RS_Port;
    GPIO_enuPin_t RW_Pin;
    GPIO_enuPort_t RW_Port;
    GPIO_enuPin_t E_Pin;
    GPIO_enuPort_t E_Port;
    // data pins
    GPIO_enuPin_t DB0_Pin;
    GPIO_enuPin_t DB1_Pin;
    GPIO_enuPin_t DB2_Pin;
    GPIO_enuPin_t DB3_Pin;
    GPIO_enuPin_t DB4_Pin;
    GPIO_enuPin_t DB5_Pin;
    GPIO_enuPin_t DB6_Pin;
    GPIO_enuPin_t DB7_Pin;
    GPIO_enuPort_t DB0_Port;
    GPIO_enuPort_t DB1_Port;
    GPIO_enuPort_t DB2_Port;
    GPIO_enuPort_t DB3_Port;
    GPIO_enuPort_t DB4_Port;
    GPIO_enuPort_t DB5_Port;
    GPIO_enuPort_t DB6_Port;
    GPIO_enuPort_t DB7_Port;
    // LCD_Configurable states
    HLCD_enuDisplyState_t dispState;
    HLCD_enuCursorState_t cursorState;
    HLCD_enuBlinkState_t blinkState;
    HLCD_enuShiftState_t shiftState;
    HLCD_enuDataLength_t dataLength;
    HLCD_enuLineDisplay_t lineDisplay;
    HLCD_enuCharFont_t charFont;

} HLCD_LCD_cfg_t;
typedef enum
{
    HLCD_LINE_1=0x00,
    HLCD_LINE_2=0x40,
    HLCD_LINE_3=0x14,
    HLCD_LINE_4=0x54,

}HLCD_LineNum_t;
/*__________________________ERROR CODE_______________________*/
typedef enum
{
    HLCD_ERR,
    HLCD_OK,
    HLCD_ERR_BUSY,
    HLCD_OK_EMPTY_QUEUE,
    HLCD_ERR_RCC_ERR

}HLCD_enuErrCode_t;

/*__________________________________public functions________________ */
HLCD_enuErrCode_t HLCD_init(uint8_t cpy_priority);
HLCD_enuErrCode_t HLCD_writeString(HLCD_LCDs_t lcd,char* ref_string);
HLCD_enuErrCode_t HLCD_writeChar(HLCD_LCDs_t lcd,char ref_string);
HLCD_enuErrCode_t HLCD_moveCursor(HLCD_LCDs_t lcd,HLCD_LineNum_t cpy_enuLine,uint8_t cpy_uint8Pos);
HLCD_enuErrCode_t HLCD_clearDisplay(HLCD_LCDs_t lcd);
HLCD_enuErrCode_t HLCD_SetCustomChar(HLCD_LCDs_t lcd,uint8_t cpy_charNUM,uint8_t* ref_charDesignArr,uint8_t cpy_charDesignArrSize);




#endif