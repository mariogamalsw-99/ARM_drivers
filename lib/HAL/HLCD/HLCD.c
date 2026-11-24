#include "HLCD.h"
#include "HLCD_private.h"
#include <stdint.h>
#include "bitwise_ops.h"
#include "RCC_driver/rcc.h"
#include "SCHED/SCHED.h"

extern const HLCD_LCD_cfg_t HLCD_cfg[];

static SCHED_Runnable_t Glob_staticenuHLCD_runnable = {
    .cyclicTimems = 5,
    .delayms = 30,
    .func = HLCD_Runnable,
    .priority = INT8_MAX};

// Buffer to carry flags and data
static uint8_t glob_staticDataQueueBuffer[NUM_OF_LCDS][DATA_QUEUE_SIZE] = {};
static uint8_t glob_staticflagsQueueBuffer[NUM_OF_LCDS][FLAGS_QUEUE_SIZE] = {};
static uint8_t glob_staticUint8QueueFront[NUM_OF_LCDS] = {0};
static uint8_t glob_staticUint8QueueRear[NUM_OF_LCDS] = {0};
static uint8_t glob_staticUint8QueueSize[NUM_OF_LCDS] = {0};

/*___________private functions*/
static void HLCD_Runnable()
{
    static uint8_t loc_staticFallEnabel[NUM_OF_LCDS] = {0};

    for (int i = 0; i < NUM_OF_LCDS; i++)
    {
        if (loc_staticFallEnabel[i])
        {
            loc_staticFallEnabel[i] = 0;
            GPIO_enuPinWrite(HLCD_cfg[i].E_Port, HLCD_cfg[i].E_Pin, GPIO_DIGITAL_OUTPUT_LOW);
        }
        else
        {
            if (stat_HLCD_voidWriteFromBufferToPins(i) == HLCD_OK)
            {
                GPIO_enuPinWrite(HLCD_cfg[i].E_Port, HLCD_cfg[i].E_Pin, GPIO_DIGITAL_OUTPUT_HIGH);
                loc_staticFallEnabel[i] = 1;
            }
        }
    }
}
static HLCD_enuErrCode_t stat_HLCD_voidWriteinBuffer(HLCD_LCDs_t cpy_myLCD, LCD_Signal_t flags, uint8_t data)
{
    HLCD_enuErrCode_t loc_enuRetErrcode = HLCD_OK;
    if (glob_staticUint8QueueSize[cpy_myLCD] == DATA_QUEUE_SIZE)
    {
        loc_enuRetErrcode = HLCD_ERR_BUSY;
    }
    else
    {
        uint8_t myf = glob_staticUint8QueueFront[cpy_myLCD];
        // write data and flags
        glob_staticDataQueueBuffer[cpy_myLCD][myf] = data;
        SET_BITS(&glob_staticflagsQueueBuffer[cpy_myLCD][myf / 8], 2, (myf % 8) * 2, flags);
        // add size
        glob_staticUint8QueueSize[cpy_myLCD]++;
        // move front
        myf = (myf + 1) % DATA_QUEUE_SIZE;
        glob_staticUint8QueueFront[cpy_myLCD] = myf;
    }
    return loc_enuRetErrcode;
}

static HLCD_enuErrCode_t stat_HLCD_voidWriteFromBufferToPins(HLCD_LCDs_t cpy_myLCD)
{
    HLCD_enuErrCode_t loc_enuRetErrcode = HLCD_OK;
    if (glob_staticUint8QueueSize[cpy_myLCD] == 0)
    {
        loc_enuRetErrcode = HLCD_OK_EMPTY_QUEUE;
    }
    else
    {
        // write flags
        uint8_t loc_ui8Data = 0;
        uint8_t loc_ui8myr = glob_staticUint8QueueRear[cpy_myLCD];

        loc_ui8Data = GET_BITS(&glob_staticflagsQueueBuffer[cpy_myLCD][loc_ui8myr / 8], MASK_2BIT, (loc_ui8myr % 8) * 2);
        GPIO_enuPinWrite(HLCD_cfg[cpy_myLCD].RS_Port, HLCD_cfg[cpy_myLCD].RS_Pin, GET_BIT(loc_ui8Data, 1));
        GPIO_enuPinWrite(HLCD_cfg[cpy_myLCD].RW_Port, HLCD_cfg[cpy_myLCD].RW_Pin, GET_BIT(loc_ui8Data, 0));

        loc_ui8Data = glob_staticDataQueueBuffer[cpy_myLCD][loc_ui8myr];
        for (int i = HLCD_cfg[cpy_myLCD].dataLength; i < 8; i++)
        {
            switch (i)
            {
            case 0:
                GPIO_enuPinWrite(HLCD_cfg[cpy_myLCD].DB0_Port, HLCD_cfg[cpy_myLCD].DB0_Pin, GET_BIT(loc_ui8Data, i));
                break;

            case 1:
                GPIO_enuPinWrite(HLCD_cfg[cpy_myLCD].DB1_Port, HLCD_cfg[cpy_myLCD].DB1_Pin, GET_BIT(loc_ui8Data, i));
                break;

            case 2:
                GPIO_enuPinWrite(HLCD_cfg[cpy_myLCD].DB2_Port, HLCD_cfg[cpy_myLCD].DB2_Pin, GET_BIT(loc_ui8Data, i));
                break;

            case 3:
                GPIO_enuPinWrite(HLCD_cfg[cpy_myLCD].DB3_Port, HLCD_cfg[cpy_myLCD].DB3_Pin, GET_BIT(loc_ui8Data, i));
                break;

            case 4:
                GPIO_enuPinWrite(HLCD_cfg[cpy_myLCD].DB4_Port, HLCD_cfg[cpy_myLCD].DB4_Pin, GET_BIT(loc_ui8Data, i));
                break;

            case 5:
                GPIO_enuPinWrite(HLCD_cfg[cpy_myLCD].DB5_Port, HLCD_cfg[cpy_myLCD].DB5_Pin, GET_BIT(loc_ui8Data, i));
                break;

            case 6:
                GPIO_enuPinWrite(HLCD_cfg[cpy_myLCD].DB6_Port, HLCD_cfg[cpy_myLCD].DB6_Pin, GET_BIT(loc_ui8Data, i));
                break;

            case 7:
                GPIO_enuPinWrite(HLCD_cfg[cpy_myLCD].DB7_Port, HLCD_cfg[cpy_myLCD].DB7_Pin, GET_BIT(loc_ui8Data, i));
                break;

            default:
                break;
            }
        }
        // move rear
        loc_ui8myr++;
        loc_ui8myr %= DATA_QUEUE_SIZE;
        glob_staticUint8QueueRear[cpy_myLCD] = loc_ui8myr;
        // decrease size
        glob_staticUint8QueueSize[cpy_myLCD]--;
    }
    return loc_enuRetErrcode;
}

HLCD_enuErrCode_t HLCD_init(uint8_t cpy_priority)
{
    HLCD_enuErrCode_t Loc_enuReturnErrCode = HLCD_OK;

    // enable port RCC
    uint8_t loc_portsArray[NUM_OF_PORTS] = {0};
    for (int i = 0; i < NUM_OF_LCDS; i++)
    {
        loc_portsArray[HLCD_cfg[i].E_Port]++;
        loc_portsArray[HLCD_cfg[i].RS_Port]++;
        loc_portsArray[HLCD_cfg[i].RW_Port]++;

        loc_portsArray[HLCD_cfg[i].DB0_Port]++;
        loc_portsArray[HLCD_cfg[i].DB1_Port]++;
        loc_portsArray[HLCD_cfg[i].DB2_Port]++;
        loc_portsArray[HLCD_cfg[i].DB3_Port]++;
        loc_portsArray[HLCD_cfg[i].DB4_Port]++;
        loc_portsArray[HLCD_cfg[i].DB5_Port]++;
        loc_portsArray[HLCD_cfg[i].DB6_Port]++;
        loc_portsArray[HLCD_cfg[i].DB7_Port]++;
    }
    ERCCS_Err loc_enuRCCErrorCode = RCC_ERR_ERROR;
    for (int i = 0; i < NUM_OF_PORTS; i++)
    {
        if (loc_portsArray[i] != 0)
        {
            switch (i)
            {
            case GPIO_PORT_A:
                loc_enuRCCErrorCode = RCC_CntrlPeripheralClck(PERIPHERAL_AHB1_GPIOA, PERIPHERAL_ENABLED);
                break;

            case GPIO_PORT_B:
                loc_enuRCCErrorCode = RCC_CntrlPeripheralClck(PERIPHERAL_AHB1_GPIOB, PERIPHERAL_ENABLED);
                break;

            case GPIO_PORT_C:
                loc_enuRCCErrorCode = RCC_CntrlPeripheralClck(PERIPHERAL_AHB1_GPIOC, PERIPHERAL_ENABLED);
                break;

            case GPIO_PORT_D:
                loc_enuRCCErrorCode = RCC_CntrlPeripheralClck(PERIPHERAL_AHB1_GPIOD, PERIPHERAL_ENABLED);
                break;

            case GPIO_PORT_E:
                loc_enuRCCErrorCode = RCC_CntrlPeripheralClck(PERIPHERAL_AHB1_GPIOE, PERIPHERAL_ENABLED);
                break;

            case GPIO_PORT_H:
                loc_enuRCCErrorCode = RCC_CntrlPeripheralClck(PERIPHERAL_AHB1_GPIOH, PERIPHERAL_ENABLED);
                break;

            default:
                break;
            }

            if (loc_enuRCCErrorCode != RCC_OK)
            {
                Loc_enuReturnErrCode = HLCD_ERR_RCC_ERR;
                break;
            }
        }
    }
    if (loc_enuRCCErrorCode == HLCD_OK)
    {
        for (int i = 0; i < NUM_OF_LCDS; i++)
        {
            // configure pins
            GPIO_enuPinCfgMode(HLCD_cfg[i].E_Port, HLCD_cfg[i].E_Pin, GPIO_DIGITAL_OUTPUT);
            GPIO_enuPinCfgMode(HLCD_cfg[i].RS_Port, HLCD_cfg[i].RS_Pin, GPIO_DIGITAL_OUTPUT);
            GPIO_enuPinCfgMode(HLCD_cfg[i].RW_Port, HLCD_cfg[i].RW_Pin, GPIO_DIGITAL_OUTPUT);
            GPIO_enuPinCfgMode(HLCD_cfg[i].DB0_Port, HLCD_cfg[i].DB0_Pin, GPIO_DIGITAL_OUTPUT);
            GPIO_enuPinCfgMode(HLCD_cfg[i].DB1_Port, HLCD_cfg[i].DB1_Pin, GPIO_DIGITAL_OUTPUT);
            GPIO_enuPinCfgMode(HLCD_cfg[i].DB2_Port, HLCD_cfg[i].DB2_Pin, GPIO_DIGITAL_OUTPUT);
            GPIO_enuPinCfgMode(HLCD_cfg[i].DB3_Port, HLCD_cfg[i].DB3_Pin, GPIO_DIGITAL_OUTPUT);
            GPIO_enuPinCfgMode(HLCD_cfg[i].DB4_Port, HLCD_cfg[i].DB4_Pin, GPIO_DIGITAL_OUTPUT);
            GPIO_enuPinCfgMode(HLCD_cfg[i].DB5_Port, HLCD_cfg[i].DB5_Pin, GPIO_DIGITAL_OUTPUT);
            GPIO_enuPinCfgMode(HLCD_cfg[i].DB6_Port, HLCD_cfg[i].DB6_Pin, GPIO_DIGITAL_OUTPUT);
            GPIO_enuPinCfgMode(HLCD_cfg[i].DB7_Port, HLCD_cfg[i].DB7_Pin, GPIO_DIGITAL_OUTPUT);

            GPIO_enuPinWrite(HLCD_cfg[i].E_Port, HLCD_cfg[i].E_Pin, GPIO_DIGITAL_OUTPUT_HIGH);
            // add intial sequence commands
            uint8_t data = 0;
            uint8_t flags = 0;
            // Functoin Set
            data |= (0b11 << 4) | (HLCD_cfg[i].lineDisplay << 3) | (HLCD_cfg[i].charFont << 2);
            stat_HLCD_voidWriteinBuffer(i, flags, data);
            // Display on/off
            data = 0;
            data |= (1 << 3) | (HLCD_cfg[i].dispState << 2) | (HLCD_cfg[i].cursorState << 1) | (HLCD_cfg[i].blinkState << 0);
            stat_HLCD_voidWriteinBuffer(i, flags, data);
            // Display Clear
            data = 0;
            data |= 1;
            stat_HLCD_voidWriteinBuffer(i, flags, data);

            // Entry Mode
            data = 0;
            data |= (1 << 2) | (0b10);
            stat_HLCD_voidWriteinBuffer(i, flags, data);
            // // Return home
            // data = 0;
            // data |= (1 << 1);
            // stat_HLCD_voidWriteinBuffer(i, flags, data);
        }
        // set priority
        Glob_staticenuHLCD_runnable.priority = cpy_priority;
        SCHED_registerRunnable(&Glob_staticenuHLCD_runnable);
    }
}
HLCD_enuErrCode_t HLCD_writeString(HLCD_LCDs_t lcd, char *ref_string)
{
    char *i = ref_string;
    HLCD_enuErrCode_t Loc_enuReturnErrCode = HLCD_OK;
    while (*i != '\0')
    {
        Loc_enuReturnErrCode = stat_HLCD_voidWriteinBuffer(lcd, LCD_WRITE_DATA, *i);
        if (Loc_enuReturnErrCode != HLCD_OK)
        {
            break;
        }
        i++;
    }
    return Loc_enuReturnErrCode;
}
HLCD_enuErrCode_t HLCD_writeChar(HLCD_LCDs_t lcd, char cpy_char)
{
    HLCD_enuErrCode_t Loc_enuReturnErrCode = HLCD_OK;

    Loc_enuReturnErrCode = stat_HLCD_voidWriteinBuffer(lcd, LCD_WRITE_DATA, cpy_char);

    return Loc_enuReturnErrCode;
}
HLCD_enuErrCode_t HLCD_moveCursor(HLCD_LCDs_t lcd, HLCD_LineNum_t cpy_enuLine, uint8_t cpy_uint8Pos)
{
    HLCD_enuErrCode_t Loc_enuReturnErrCode = HLCD_OK;

    Loc_enuReturnErrCode = stat_HLCD_voidWriteinBuffer(lcd, LCD_WRITE_CMD, LCD_CMD_SET_DDRAM_ADDRESS | (cpy_enuLine + cpy_uint8Pos));

    return Loc_enuReturnErrCode;
}
HLCD_enuErrCode_t HLCD_clearDisplay(HLCD_LCDs_t lcd)
{
    HLCD_enuErrCode_t Loc_enuReturnErrCode = HLCD_OK;

    Loc_enuReturnErrCode = stat_HLCD_voidWriteinBuffer(lcd, LCD_WRITE_CMD, LCD_CMD_CLEAR_DISPLAY);

    return Loc_enuReturnErrCode;
}
HLCD_enuErrCode_t HLCD_SetCustomChar(HLCD_LCDs_t lcd, uint8_t cpy_charNUM, uint8_t *ref_charDesignArr, uint8_t cpy_charDesignArrSize)
{
    HLCD_enuErrCode_t Loc_enuReturnErrCode = HLCD_OK;

    Loc_enuReturnErrCode = stat_HLCD_voidWriteinBuffer(lcd, LCD_WRITE_CMD, LCD_CMD_SET_CGRAM_ADDRESS | (CG_RAM_BASE_ADDRESS + (8 * cpy_charNUM)));
    if (Loc_enuReturnErrCode == HLCD_OK)
    {
        for (int i = 0; i < cpy_charDesignArrSize; i++)
        {
            Loc_enuReturnErrCode = stat_HLCD_voidWriteinBuffer(lcd, LCD_WRITE_DATA, ref_charDesignArr[i]);
            if(Loc_enuReturnErrCode != HLCD_OK)
            {
                break;
            }
        }
    }

    return Loc_enuReturnErrCode;
}
