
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


#define UI_GRAY             (uint16_t)color565(152, 169, 184)

#define UI_BACKGROUND       (uint16_t)color565(9, 15, 23)
#define UI_PANEL            (uint16_t)color565(28, 41, 56)
#define UI_POWER_ON         (uint16_t)color565(48, 217, 154)
#define UI_SET_BACKGROUND   (uint16_t)color565(21, 35, 45)

#define UI_CURRENT          (uint16_t)color565(101, 200, 255)
#define UI_VOLTAGE          (uint16_t)color565(67, 232, 187)

#define UI_LINE             (uint16_t)color565(52, 67, 84)
#define UI_TEMP             (uint16_t)color565(243, 188, 114)


typedef struct 
{
    uint16_t current;
    uint16_t voltage;
}hmi_dash_measure_t;;

typedef enum
{
    HMI_DASH_SET_VOLTAGE = 0U,
    HMI_DASH_SET_CURRENT,
}hmi_dash_set_itens_t;


static hmi_dash_measure_t hmi_dash_measure = {0};
//==========================================================================================================================================================//

void hmi_dash_init(void);
void hmi_dash_1ms_clock(void);
void hmi_dash_update(void);

//==========================================================================================================================================================//

static void hmi_dash_show_header(void);
static void hmi_dash_show_voltage(void);
static void hmi_dash_show_current(void);
static void hmi_dash_show_temp(void);

static void hmi_dash_update_voltage(uint16_t volts);
static void hmi_dash_update_amps(uint16_t amps);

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

    ST7735_WriteString(101, 52, "2",Font_7x10, UI_BACKGROUND, voltage);
}

//==========================================================================================================================================================//

static void hmi_dash_show_current(void)
{
    ST7735_WriteString(6, 62, "CURRENT",Font_7x10, UI_GRAY, UI_BACKGROUND);
    ST7735_WriteString(130, 79, "mA",Font_11x18, UI_CURRENT, UI_BACKGROUND);

    // Current setpoint
    ST7735_FillRectangle(6, 95, 148, 12, UI_SET_BACKGROUND);
    ST7735_WriteString(10, 97, "SET",Font_7x10, UI_GRAY, UI_SET_BACKGROUND);
    ST7735_WriteString(101, 97, "1.000 A",Font_7x10, WHITE, UI_SET_BACKGROUND);
}

//==========================================================================================================================================================//

static void hmi_dash_show_voltage(void)
{
    ST7735_WriteString(6, 15, "VOLTAGE",Font_7x10, UI_GRAY, UI_BACKGROUND);
    ST7735_WriteString(130, 33, "V", Font_11x18, UI_VOLTAGE, UI_BACKGROUND);

    // Voltage setpoint
    ST7735_FillRectangle(6, 49, 148, 12, UI_SET_BACKGROUND);
    ST7735_WriteString(10, 51, "SET", Font_7x10, UI_GRAY , UI_SET_BACKGROUND);
    ST7735_WriteString(94, 51, "024.80 V", Font_7x10, WHITE, UI_SET_BACKGROUND);  
}

//==========================================================================================================================================================//

static void hmi_dash_show_header(void)
{
    ST7735_FillRectangle(0, 0, 160, 128, UI_BACKGROUND);

    ST7735_FillRectangle(0, 0, 160, 12, UI_PANEL);

    ST7735_WriteString  (5, 2, "DC PSU", Font_7x10, WHITE, UI_PANEL);
    ST7735_WriteString  (67, 2, "CV", Font_7x10, UI_POWER_ON, UI_PANEL);

    ST7735_FillRectangle(94, 1, 64, 12, UI_POWER_ON);
    ST7735_FillRectangle(99, 5, 4, 4, BLACK);

    ST7735_WriteString  (110, 2, "OUT ON",Font_7x10, BLACK, UI_POWER_ON);
}

//==========================================================================================================================================================//

void hmi_dash_init(void)
{
    hmi_dash_show_header();
    hmi_dash_show_voltage();
    hmi_dash_show_current();
    hmi_dash_show_temp();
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

void hmi_dash_button(btn_event_data_t btn_data)
{
    switch (btn_data.id)
    {
        case BT_UP_ID:
        break;
        case BT_DOWN_ID:
        HAL_GPIO_WritePin(LED_USER_GPIO_Port, LED_USER_Pin, 1);
        break;
        
        case BT_LEFT_ID:
        break;
        case BT_RIGHT_ID:
        break;
        case BT_OUT_ENABLE_ID:
        break;
        default:
        break;
    }
}

//==========================================================================================================================================================//