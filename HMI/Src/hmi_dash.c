
//==========================================================================================================================================================//

#include "hmi_dash.h"
#include "ST7735.h"
#include "amperimeter.h"
#include "fonts.h"
#include <stdio.h>
#include "main.h"
#include "stm32f1xx_hal.h"
#include "voltmeter.h"


uint16_t set_bg  = color565(21, 35, 45);
uint16_t gray    = color565(152, 169, 184);
uint16_t voltage = color565(67, 232, 187);
uint16_t current = color565(101, 200, 255);
uint16_t temp    = color565(243, 188, 114);
uint16_t line    = color565(52, 67, 84);

#define APP_CURRENT_MAX    1000U
#define APP_CURRENT_DAC_MAX 546U

#define UI_GRAY             (uint16_t)color565(152, 169, 184)

#define UI_BACKGROUND       (uint16_t)color565(9, 15, 23)
#define UI_PANEL            (uint16_t)color565(28, 41, 56)
#define UI_POWER_ON         (uint16_t)color565(48, 217, 154)
#define UI_POWER_OFF        (uint16_t)color565(240, 85, 85)
#define UI_SET_BACKGROUND   (uint16_t)color565(21, 35, 45)

#define UI_CURRENT          (uint16_t)color565(101, 200, 255)
#define UI_VOLTAGE          (uint16_t)color565(67, 232, 187)

#define UI_LINE             (uint16_t)color565(52, 67, 84)
#define UI_TEMP             (uint16_t)color565(243, 188, 114)

typedef enum
{
    SET_1ST_DIGIT = 0U,
    SET_2ND_DIGIT,
    SET_3RD_DIGIT,
    SET_4TH_DIGIT,
    SET_5TH_DIGIT,
    NUMBER_OF_SET_DIGITS
} hmi_dash_set_digit_t;

typedef struct 
{
    uint16_t current;
    uint16_t voltage;

    hmi_dash_out_status_t out_status;

}hmi_dash_data_t;

typedef enum
{
    HMI_DASH_SET_VOLTAGE = 0U,
    HMI_DASH_SET_CURRENT,
}hmi_dash_set_itens_t;

typedef enum
{
    HMI_CURSOR_IS_DISABLE = 0U,
    HMI_CURSOR_IS_ENABLE,
}hmi_cursor_status_t;

typedef struct 
{
    uint8_t digit_voltage[NUMBER_OF_SET_DIGITS];
    uint8_t digit_current[SET_5TH_DIGIT];

    uint8_t index;

    uint8_t last_index_voltage;
    uint8_t last_index_current;

    hmi_dash_set_itens_t item;

    hmi_cursor_status_t cursor_status_current;
    hmi_cursor_status_t cursor_status_voltage;

}hmi_dash_digit_set_item_t;

//==========================================================================================================================================================//

static hmi_dash_digit_set_item_t hmi_dash_set = {0};
static hmi_dash_data_t           hmi_dash_data = {0};

//==========================================================================================================================================================//

void hmi_dash_init(void);
void hmi_dash_1ms_clock(void);
void hmi_dash_update(void);

uint16_t hmi_dash_get_current_set(void);
uint16_t hmi_dash_get_voltage_set(void);

hmi_dash_out_status_t hmi_dash_get_out_status(void);

//==========================================================================================================================================================//

static void hmi_dash_show_header(void);
static void hmi_dash_show_voltage(void);
static void hmi_dash_show_current(void);
static void hmi_dash_show_temp(void);
static void hmi_dash_show_out_status(void);
static void hmi_dash_show_control_type(void);

static void hmi_dash_update_voltage(uint16_t volts);
static void hmi_dash_update_amps(uint16_t amps);

static void hmi_dash_update_cursor_set_voltage(uint8_t index, hmi_cursor_status_t status);
static void hmi_dash_update_cursor_set_current(uint8_t index, hmi_cursor_status_t status);

static void hmi_dash_update_all_cursor(void);

static void hmi_dash_update_set_voltage(uint16_t set);
static void hmi_dash_update_set_current(uint16_t set);

static void hmi_dash_out_toggle(void);

static uint16_t hmi_dash_vector_voltage_to_value(void);
static uint16_t hmi_dash_vector_current_to_value(void);

//==========================================================================================================================================================//

uint16_t hmi_dash_get_current_set(void)
{
    return hmi_dash_data.current;
}

//==========================================================================================================================================================//

uint16_t hmi_dash_get_voltage_set(void)
{
    return hmi_dash_data.voltage;
}

//==========================================================================================================================================================//

hmi_dash_out_status_t hmi_dash_get_out_status(void)
{
    return hmi_dash_data.out_status;
}

//==========================================================================================================================================================//

static void hmi_dash_show_temp(void)
{
    ST7735_FillRectangle(0, 107, 160, 21, UI_PANEL);

    ST7735_FillRectangle(44, 109, 1, 17, UI_LINE);
    ST7735_FillRectangle(84, 109, 1, 17, UI_LINE);
    ST7735_FillRectangle(124, 109, 1, 17, UI_LINE);

    // MOSFET
    ST7735_WriteString(1, 107, "MOSFET",Font_7x10, UI_GRAY, UI_PANEL);
    ST7735_WriteString(8, 117, "42 C",Font_7x10, UI_TEMP , UI_PANEL);

    // DIODO
    ST7735_WriteString(47, 107, "DIODO", Font_7x10, UI_GRAY, UI_PANEL);
    ST7735_WriteString(50, 117, "38 C",Font_7x10, UI_TEMP , UI_PANEL);

    // TRANSFORMADOR
    ST7735_WriteString(87, 107, "TRAFO",Font_7x10, UI_GRAY, UI_PANEL);
    ST7735_WriteString(90, 117, "45 C",Font_7x10, UI_TEMP , UI_PANEL);

    // PWM
    ST7735_WriteString(132, 107, "PWM",Font_7x10, UI_GRAY, UI_PANEL);
    ST7735_WriteString(132, 117, "32%", Font_7x10, WHITE, UI_PANEL);
}

//==========================================================================================================================================================//

static void hmi_dash_show_current(void)
{
    ST7735_WriteString(6, 62, "CURRENT",Font_7x10, UI_GRAY, UI_BACKGROUND);
    ST7735_WriteString(130, 79, "mA",Font_11x18, UI_CURRENT, UI_BACKGROUND);

    // Current setpoint
    ST7735_FillRectangle(6, 95, 148, 12, UI_SET_BACKGROUND);
    ST7735_WriteString(10, 97, "SET",Font_7x10, UI_GRAY, UI_SET_BACKGROUND);
}

//==========================================================================================================================================================//

static void hmi_dash_show_voltage(void)
{
    ST7735_WriteString(6, 15, "VOLTAGE",Font_7x10, UI_GRAY, UI_BACKGROUND);
    ST7735_WriteString(130, 33, "V", Font_11x18, UI_VOLTAGE, UI_BACKGROUND);

    // Voltage setpoint
    ST7735_FillRectangle(6, 49, 148, 12, UI_SET_BACKGROUND);
    ST7735_WriteString(10, 51, "SET", Font_7x10, UI_GRAY , UI_SET_BACKGROUND);
}

//==========================================================================================================================================================//

static void hmi_dash_show_header(void)
{
    ST7735_FillRectangle(0, 0, 160, 128, UI_BACKGROUND);
    ST7735_FillRectangle(0, 0, 160, 12, UI_PANEL);
    ST7735_WriteString  (5, 2, "DC PSU", Font_7x10, WHITE, UI_PANEL);
}

//==========================================================================================================================================================//

static void hmi_dash_show_control_type(void)
{
    ST7735_WriteString  (67, 2, "CV", Font_7x10, UI_POWER_ON, UI_PANEL);
}

//==========================================================================================================================================================//

static void hmi_dash_show_out_status(void)
{
    if(hmi_dash_data.out_status == HMI_DASH_OUT_ON)
    {
        ST7735_FillRectangle(94, 1, 64, 12, UI_POWER_ON);
        ST7735_WriteString  (108, 2, "OUT ON ",Font_7x10, BLACK, UI_POWER_ON);
    }
    else 
    {
        ST7735_FillRectangle(94, 1, 64, 12, UI_POWER_OFF);
        ST7735_WriteString  (108, 2, "OUT OFF",Font_7x10, BLACK, UI_POWER_OFF);
    }
    ST7735_FillRectangle(99, 5, 4, 4, BLACK);
}

//==========================================================================================================================================================//

void hmi_dash_init(void)
{
    hmi_dash_show_header();
    hmi_dash_show_out_status();
    hmi_dash_show_voltage();
    hmi_dash_show_current();
    hmi_dash_show_temp();
    hmi_dash_show_control_type();

    hmi_dash_set.digit_voltage[SET_1ST_DIGIT] = 0; 
    hmi_dash_set.digit_voltage[SET_2ND_DIGIT] = 0;
    hmi_dash_set.digit_voltage[SET_3RD_DIGIT] = 0;
    hmi_dash_set.digit_voltage[SET_4TH_DIGIT] = 0;
    hmi_dash_set.digit_voltage[SET_5TH_DIGIT] = 0;

    hmi_dash_set.digit_current[SET_1ST_DIGIT] = 0; 
    hmi_dash_set.digit_current[SET_2ND_DIGIT] = 0;
    hmi_dash_set.digit_current[SET_3RD_DIGIT] = 0;
    hmi_dash_set.digit_current[SET_4TH_DIGIT] = 0;

    hmi_dash_set.cursor_status_voltage = HMI_CURSOR_IS_ENABLE;
    hmi_dash_set.cursor_status_current = HMI_CURSOR_IS_DISABLE;

    hmi_dash_update_all_cursor();
}

//==========================================================================================================================================================//

void hmi_dash_1ms_clock(void)
{

}

//==========================================================================================================================================================//

static void hmi_dash_update_voltage(uint16_t volts)
{
    char sz_string[20];

    snprintf(sz_string, sizeof(sz_string), "%03u.%02u", (unsigned int)(volts / 100), (unsigned int)(volts % 100));
    ST7735_WriteString(6, 25, sz_string,Font_16x26, UI_VOLTAGE, UI_BACKGROUND);
}

//==========================================================================================================================================================//

static void hmi_dash_update_amps(uint16_t amps)
{
    char sz_string[20];

    snprintf(sz_string, sizeof(sz_string), "%u.%03u",(unsigned int)(amps / 1000U),(unsigned int)(amps % 1000U));
    ST7735_WriteString(6, 72, sz_string,Font_16x26, UI_CURRENT, UI_BACKGROUND);
}

//==========================================================================================================================================================//

void hmi_dash_update(void)
{
    static uint32_t last_tick = 0;

    if(HAL_GetTick() - last_tick > 10)
    {
        hmi_dash_update_voltage(voltmeter_get_voltage());
        hmi_dash_update_amps(amperimeter_get_miliampere());

        last_tick  = HAL_GetTick();
    }
}

//==========================================================================================================================================================//

static uint16_t hmi_dash_vector_voltage_to_value(void)
{
    uint16_t value = 0; 

    value += hmi_dash_set.digit_voltage[SET_1ST_DIGIT]  * 10000; 
    value += hmi_dash_set.digit_voltage[SET_2ND_DIGIT]  * 1000;
    value += hmi_dash_set.digit_voltage[SET_3RD_DIGIT]  * 100;
    value += hmi_dash_set.digit_voltage[SET_4TH_DIGIT]  * 10;
    value += hmi_dash_set.digit_voltage[SET_5TH_DIGIT]  * 1;

    return value;
}

//==========================================================================================================================================================//

static uint16_t hmi_dash_vector_current_to_value(void)
{
    uint16_t value = 0; 

    value += hmi_dash_set.digit_current[SET_1ST_DIGIT]  * 1000; 
    value += hmi_dash_set.digit_current[SET_2ND_DIGIT]  * 100;
    value += hmi_dash_set.digit_current[SET_3RD_DIGIT]  * 10;
    value += hmi_dash_set.digit_current[SET_4TH_DIGIT]  * 1;

    return value;
}

//==========================================================================================================================================================//

static void hmi_dash_update_set_voltage(uint16_t set)
{
    char sz_string[30];
    snprintf(sz_string, sizeof(sz_string), "%03u.%02u", (unsigned int)(set/ 100), (unsigned int)(set % 100));
    ST7735_WriteString(94, 51,sz_string, Font_7x10, WHITE, UI_SET_BACKGROUND);  
}

//==========================================================================================================================================================//

static void hmi_dash_update_set_current(uint16_t set)
{
    char sz_string[30];
    snprintf(sz_string, sizeof(sz_string), "%u.%03u",(unsigned int)(set / 1000U),(unsigned int)(set % 1000U));
    ST7735_WriteString(101, 97, sz_string,Font_7x10, WHITE, UI_SET_BACKGROUND);
}

//==========================================================================================================================================================//

static void hmi_dash_update_cursor_set_voltage(uint8_t index, hmi_cursor_status_t status)
{
    char sz_string[30];

    const uint8_t vector_cursor [] =
    {
        94, 101, 108, 122, 129
    };

    snprintf(sz_string, sizeof(sz_string), "%u", hmi_dash_set.digit_voltage[index]);

    if(status == HMI_CURSOR_IS_ENABLE)
    {
        ST7735_WriteString(vector_cursor[index ], 51, sz_string,Font_7x10, UI_BACKGROUND, UI_VOLTAGE);
    }
    else
    {
        ST7735_WriteString(vector_cursor[index ], 51, sz_string,Font_7x10, UI_VOLTAGE, UI_BACKGROUND);
    }
}

//==========================================================================================================================================================//

static void hmi_dash_update_cursor_set_current(uint8_t index, hmi_cursor_status_t status)
{
    char  sz_string[30];

    const uint8_t vector_cursor [] =
    {
        101, 115, 122, 129,
    };

    snprintf(sz_string, sizeof(sz_string), "%u", hmi_dash_set.digit_current[index]);

    if(status == HMI_CURSOR_IS_ENABLE)
    {
        ST7735_WriteString(vector_cursor[index ], 97, sz_string,Font_7x10, UI_BACKGROUND, UI_VOLTAGE);
    }
    else
    {
        ST7735_WriteString(vector_cursor[index ], 97, sz_string,Font_7x10, UI_VOLTAGE, UI_BACKGROUND);
    }
}

//==========================================================================================================================================================//

static void hmi_dash_update_all_cursor(void)
{
    uint16_t voltage_set = hmi_dash_vector_voltage_to_value();
    uint16_t current_set = hmi_dash_vector_current_to_value();

    hmi_dash_update_set_current(current_set);
    hmi_dash_update_set_voltage(voltage_set);

    switch(hmi_dash_set.item)
    {
        case HMI_DASH_SET_VOLTAGE:
            hmi_dash_set.cursor_status_current = HMI_CURSOR_IS_DISABLE;
            hmi_dash_set.cursor_status_voltage = HMI_CURSOR_IS_ENABLE;
            hmi_dash_update_cursor_set_voltage(hmi_dash_set.index,HMI_CURSOR_IS_ENABLE);
        break;
        case HMI_DASH_SET_CURRENT:
            hmi_dash_set.cursor_status_current = HMI_CURSOR_IS_ENABLE;
            hmi_dash_set.cursor_status_voltage = HMI_CURSOR_IS_DISABLE;
            hmi_dash_update_cursor_set_current(hmi_dash_set.index,HMI_CURSOR_IS_ENABLE);
        break;
        default:
        break;
    }
    hmi_dash_data.current = current_set;
    hmi_dash_data.voltage = voltage_set;
}

//==========================================================================================================================================================//


static void hmi_dash_out_toggle(void)
{
    switch (hmi_dash_data.out_status)
    {
        case HMI_DASH_OUT_OFF:
            hmi_dash_data.out_status = HMI_DASH_OUT_ON;
        break;
        case HMI_DASH_OUT_ON:
            hmi_dash_data.out_status = HMI_DASH_OUT_OFF;
        break;
        default:
        break;
    }

    hmi_dash_show_out_status();
}

//==========================================================================================================================================================//

static void hmi_dash_increment_cursor(void)
{
    uint8_t MAX_CURSOR;

    if(hmi_dash_set.item == HMI_DASH_SET_VOLTAGE)
    {
        MAX_CURSOR = 4;
    }
    else
    {
        MAX_CURSOR = 3;
    }
    if(hmi_dash_set.index < MAX_CURSOR)
    {
        hmi_dash_set.index++;
    }
}

//==========================================================================================================================================================//

static void hmi_dash_decrement_cursor(void)
{
    if(hmi_dash_set.index > 0)
    {
        hmi_dash_set.index--;
    }
}

//==========================================================================================================================================================//

static void hmi_dash_item_toggle(void)
{
    switch(hmi_dash_set.item)
    {
        case HMI_DASH_SET_VOLTAGE:
            hmi_dash_set.last_index_voltage = hmi_dash_set.index;   //salva o ultimo estado do item,
            hmi_dash_set.item = HMI_DASH_SET_CURRENT;
            hmi_dash_set.index = hmi_dash_set.last_index_current;   //atualiza o ultimo estado do novo item
        break;
        case HMI_DASH_SET_CURRENT:
            hmi_dash_set.last_index_current = hmi_dash_set.index;              
            hmi_dash_set.item = HMI_DASH_SET_VOLTAGE;
            hmi_dash_set.index = hmi_dash_set.last_index_voltage;
        break;
        default:
        break;
    }
}

//==========================================================================================================================================================//

static void hmi_dash_increment_digit(void)
{
    switch(hmi_dash_set.item)
    {
        case HMI_DASH_SET_VOLTAGE:

            hmi_dash_set.digit_voltage[hmi_dash_set.index]++;

            if(hmi_dash_set.digit_voltage[hmi_dash_set.index] > 9)
            {
                hmi_dash_set.digit_voltage[hmi_dash_set.index] = 0;
       
                if(hmi_dash_set.index > SET_1ST_DIGIT)
                {
                    hmi_dash_set.index --;

                    hmi_dash_set.digit_voltage[hmi_dash_set.index] += 1;
                }
            }

            if(hmi_dash_set.digit_voltage[SET_1ST_DIGIT] > 5)
            {
                hmi_dash_set.digit_voltage[SET_1ST_DIGIT] = 5; 
                hmi_dash_set.digit_voltage[SET_2ND_DIGIT] = 0;
                hmi_dash_set.digit_voltage[SET_3RD_DIGIT] = 0;
                hmi_dash_set.digit_voltage[SET_4TH_DIGIT] = 0;
                hmi_dash_set.digit_voltage[SET_5TH_DIGIT] = 0;
            }
        break;
        case HMI_DASH_SET_CURRENT:

            hmi_dash_set.digit_current[hmi_dash_set.index]++;

            if(hmi_dash_set.digit_current[hmi_dash_set.index] > 9)
            {
                hmi_dash_set.digit_current[hmi_dash_set.index] = 0;
       
                if(hmi_dash_set.index > SET_1ST_DIGIT)
                {
                    hmi_dash_set.index --;

                    hmi_dash_set.digit_current[hmi_dash_set.index] += 1;
                }
            }

            if(hmi_dash_set.digit_voltage[SET_1ST_DIGIT] > 1)
            {
                hmi_dash_set.digit_current[SET_1ST_DIGIT] = 1; 
                hmi_dash_set.digit_current[SET_2ND_DIGIT] = 0;
                hmi_dash_set.digit_current[SET_3RD_DIGIT] = 0;
                hmi_dash_set.digit_current[SET_4TH_DIGIT] = 0;
            }
        break;
        default:
        break;
    }
}

//==========================================================================================================================================================//

static void hmi_dash_decrement_digit(void)
{
    switch(hmi_dash_set.item)
    {
        case HMI_DASH_SET_VOLTAGE:

            if(hmi_dash_set.digit_voltage[hmi_dash_set.index] > 0)
            {
                hmi_dash_set.digit_voltage[hmi_dash_set.index]--;

                if(hmi_dash_set.digit_voltage[hmi_dash_set.index] == 0)
                {
                    if(hmi_dash_set.index < SET_5TH_DIGIT)
                    {
                        hmi_dash_set.index++;
                    }
                }
            }
        break;
        case HMI_DASH_SET_CURRENT:
            if(hmi_dash_set.digit_current[hmi_dash_set.index] > 0)
            {
                hmi_dash_set.digit_current[hmi_dash_set.index]--;

                if(hmi_dash_set.digit_current[hmi_dash_set.index] == 0)
                {
                    if(hmi_dash_set.index < SET_4TH_DIGIT)
                    {
                        hmi_dash_set.index++;
                    }
                }
            }
        break;
        default:
        break;
    }
}

//==========================================================================================================================================================//

void hmi_dash_button(btn_event_data_t btn_data)
{
    switch (btn_data.id)
    {
        case BT_UP_ID:
            hmi_dash_increment_digit();
        break;
        case BT_DOWN_ID:
             hmi_dash_decrement_digit();
        break;
        case BT_LEFT_ID:
            hmi_dash_decrement_cursor();
        break;
        case BT_RIGHT_ID:
            hmi_dash_increment_cursor();
        break;
        case BT_OUT_ENABLE_ID:
            hmi_dash_out_toggle();
        break;
        case BT_CC_CV_ID:
            hmi_dash_item_toggle();
        break;
        default:
        break;
    }

    hmi_dash_update_all_cursor();
}

//==========================================================================================================================================================//