

//==============================================================================================================================//
#include "button.h"
#include "hmi_dash.h"
#include "main.h"
#include "stm32f103xb.h"
#include "stm32f1xx_hal.h"
#include "stm32f1xx_hal_gpio.h"
#include <stdint.h>
#include "button.h"
//==============================================================================================================================//


typedef struct 
{
    GPIO_TypeDef *GPIO;
    uint16_t pin;
}btn_gpio_cfg;

void button_event_data(btn_event_id_types_t btn_id, button_press_types_t press_type);

typedef struct 
{
    btn_gpio_cfg cfg;

    btn_event_id_types_t id;
    button_state_types_t btn_state;
    button_state_types_t last_pin_state;


    uint32_t current_time;

    void(*button_handler)(btn_event_id_types_t, button_press_types_t);
}btn_data_t;

//====================================================================================================================================//

static btn_data_t btn_data_vector[] =
{
    {
        {
            BT_DOWN_GPIO_Port,
            BT_DOWN_Pin,
        },
        BT_DOWN_ID,
        BUTTON_RELEASE,
        BUTTON_RELEASE,
        0,
        button_event_data
    },
    {
        {
            BT_UP_GPIO_Port,
            BT_UP_Pin
        },
        BT_UP_ID,
        BUTTON_RELEASE,
        BUTTON_RELEASE ,
        0,
        button_event_data     
    },
    {
        {
            BT_LEFT_GPIO_Port,
            BT_LEFT_Pin,
        },
        BT_LEFT_ID,
        BUTTON_RELEASE,
        BUTTON_RELEASE,
        0,
        button_event_data
    },
    {
        {
            BT_RIGHT_GPIO_Port,
            BT_RIGHT_Pin
        },
        BT_RIGHT_ID,
        BUTTON_RELEASE,
        BUTTON_RELEASE ,
        0,
        button_event_data     
    },
        {
        {
            BT_OUT_ENABLE_GPIO_Port,
            BT_OUT_ENABLE_Pin
        },
        BT_OUT_ENABLE_ID,
        BUTTON_RELEASE,
        BUTTON_RELEASE ,
        0,
        button_event_data     
    },
    {
        {
            BT_CC_CV_GPIO_Port,
            BT_CC_CV_Pin
        },
        BT_CC_CV_ID,
        BUTTON_RELEASE,
        BUTTON_RELEASE ,
        0,
        button_event_data     
    }
};


//====================================================================================================================================//

void buttons_init(void);
void buttons_update(void);
void buttons_1ms_clock(void);
void buttons_deinit(void);
void button_event(void);


void button_scan_event(btn_data_t * btn);

//====================================================================================================================================//

void button_scan_event(btn_data_t * btn)
{
    GPIO_PinState pin = HAL_GPIO_ReadPin(btn->cfg.GPIO, btn->cfg.pin);
    

    if((pin == GPIO_PIN_RESET) && (btn->last_pin_state == BUTTON_RELEASE))
    {
        btn->last_pin_state = BUTTON_PRESSED;
        btn->btn_state      = BUTTON_PRESSED;
        btn->current_time =  HAL_GetTick();
    }

    if((pin == GPIO_PIN_SET) && (btn->last_pin_state == BUTTON_PRESSED))
    {

        if(HAL_GetTick() -  btn->current_time > 50)
        {
            btn->button_handler(btn->id, BUTTON_SHORT_PRESS);
            btn->last_pin_state = BUTTON_RELEASE;
        }
    
    }
    if((pin == GPIO_PIN_RESET) && (btn->last_pin_state == BUTTON_PRESSED))
    {

        if(HAL_GetTick() -  btn->current_time > 600)
        {
            btn->button_handler(btn->id, BUTTON_LONG_PRESS);
            btn->last_pin_state = BUTTON_RELEASE;
        }
    }
}

//====================================================================================================================================//

void button_event_data(btn_event_id_types_t btn_id, button_press_types_t press_type)
{
    btn_event_data_t btn_event;

    btn_event.id = btn_id;
    btn_event.press_type = press_type;

    hmi_dash_button(btn_event);
}

//==============================================================================================================================//

void buttons_init(void)
{


}

//==============================================================================================================================//

void buttons_update(void)
{
    for(uint8_t index = 0; index < 6; index ++)
    {
        button_scan_event(&btn_data_vector[index]);      
    }

}

//==============================================================================================================================//

void buttons_1ms_clock(void)
{


}

//==============================================================================================================================//

void buttons_deinit(void)
{


}

//==============================================================================================================================//