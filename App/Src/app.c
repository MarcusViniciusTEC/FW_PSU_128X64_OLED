

#include "app.h"
#include "stdint.h"
#include "dac.h"
#include "hmi_dash.h"
#include "amperimeter.h"
#include "stm32f1xx_hal.h"
#include "stm32f1xx_hal_gpio.h"
#include "voltmeter.h"

#define HV_OUTPUT_REALY_ON()  HAL_GPIO_WritePin(RELAY_OUT_ENABLE_GPIO_Port, RELAY_OUT_ENABLE_Pin, GPIO_PIN_SET)
#define HV_OUTPUT_REALY_OFF()  HAL_GPIO_WritePin(RELAY_OUT_ENABLE_GPIO_Port, RELAY_OUT_ENABLE_Pin, GPIO_PIN_RESET)


//==========================================================================================================================================================//

void app_init(void);
void app_update(void);


static void app_psu_voltage_ramp(void);
static void app_psu_disable(void);

//==========================================================================================================================================================//

typedef enum
{

    APP_PSU_STATE_INIT = 0U,
    APP_PSU_STATE_START,
    APP_PSU_STATE_RAMP,
    APP_PSU_STATE_RUN,
    APP_PSU_STATE_STOP,
    APP_PSU_STATE_FAULT
}app_psu_states_t;

typedef struct 
{
    app_psu_states_t state;
}app_data_t;


typedef struct 
{
    uint16_t last_setpoint;
    uint16_t setpoint;
    uint16_t dac;
    int error;
}app_item_ctrl_t;



typedef struct 
{


    app_item_ctrl_t voltage;
    app_item_ctrl_t current;

    volatile uint16_t time_execution_update_ramp_1ms;
}app_psu_ctrl_t;


//==========================================================================================================================================================//

static app_data_t app_data = {0};
static app_psu_ctrl_t app_psu_ctrl = {0};
//==========================================================================================================================================================//

void app_init(void)
{
    dac_init();

    app_data.state = APP_PSU_STATE_INIT;

    app_psu_ctrl.current.setpoint = 0;
    app_psu_ctrl.voltage.setpoint = 0;

    app_psu_ctrl.current.dac = 0;
    app_psu_ctrl.voltage.dac = 0;
}

//==========================================================================================================================================================//

void app_1ms_clock(void)
{
    if(app_psu_ctrl.time_execution_update_ramp_1ms > 0)
    {
        app_psu_ctrl.time_execution_update_ramp_1ms--;
    }
}

//==========================================================================================================================================================//

static void app_psu_voltage_ramp(void)
{
    uint16_t voltage = voltmeter_get_voltage();
  
    if(app_psu_ctrl.time_execution_update_ramp_1ms == 0)
    {
        if(voltage < app_psu_ctrl.voltage.setpoint)
        {
            if(app_psu_ctrl.voltage.dac < dac_get_max_value())
            {
                app_psu_ctrl.voltage.dac++;
            }
        }
        else
        {
            if(app_psu_ctrl.voltage.dac > 0)
            {
                app_psu_ctrl.voltage.dac--;
            }
        }
        app_psu_ctrl.time_execution_update_ramp_1ms = 1;
    }

    app_psu_ctrl.voltage.error = voltage - app_psu_ctrl.voltage.setpoint;

    dac_set(DAC_CHANNEL_VOLTAGE, app_psu_ctrl.voltage.dac);

    if((app_psu_ctrl.voltage.error >= -600) && (app_psu_ctrl.voltage.error <= 600))
    {
        app_data.state = APP_PSU_STATE_RUN;
    }
}

//==========================================================================================================================================================//

void app_psu_disable(void)
{
    HV_OUTPUT_REALY_OFF();

    dac_set(DAC_CHANNEL_CURRENT, 0);
    dac_set(DAC_CHANNEL_VOLTAGE, 0);     
    
    HAL_GPIO_WritePin(LED_OUT_GPIO_Port, LED_OUT_Pin, GPIO_PIN_RESET);
}

//==========================================================================================================================================================//
#define APP_CURRENT_MAX    1000U
#define APP_CURRENT_DAC_MAX 600U

void app_update(void)
{
    app_psu_ctrl.current.setpoint = hmi_dash_get_current_set();
    app_psu_ctrl.voltage.setpoint = hmi_dash_get_voltage_set();

    static uint32_t last_tick = 0;


    switch (app_data.state)
    {
        case APP_PSU_STATE_INIT:
            
            app_psu_disable();
            app_data.state = APP_PSU_STATE_START;
        break;
        case APP_PSU_STATE_START:

            if(hmi_dash_get_out_status() == HMI_DASH_OUT_ON)
            {
                app_data.state = APP_PSU_STATE_RAMP;
            }
        break;
        case APP_PSU_STATE_RAMP:
            
            HV_OUTPUT_REALY_ON();

            dac_set(DAC_CHANNEL_CURRENT, 100);

            app_psu_voltage_ramp();

            app_psu_ctrl.voltage.last_setpoint = app_psu_ctrl.voltage.setpoint;

        break;
        case APP_PSU_STATE_RUN:

            if(HAL_GetTick() - last_tick > 500)
            {
                HAL_GPIO_TogglePin(LED_OUT_GPIO_Port, LED_OUT_Pin);

                last_tick = HAL_GetTick();
            }

            app_psu_ctrl.current.dac = ((uint32_t)app_psu_ctrl.current.setpoint * APP_CURRENT_DAC_MAX) / APP_CURRENT_MAX;

            dac_set(DAC_CHANNEL_CURRENT, app_psu_ctrl.current.dac);
            dac_set(DAC_CHANNEL_VOLTAGE, app_psu_ctrl.voltage.dac);

            if(app_psu_ctrl.voltage.setpoint != app_psu_ctrl.voltage.last_setpoint)
            {
                app_data.state = APP_PSU_STATE_RAMP;
            }
            if(hmi_dash_get_out_status() == HMI_DASH_OUT_OFF)
            {
                app_psu_disable();
                app_data.state = APP_PSU_STATE_START;
            }

        break;
        case APP_PSU_STATE_STOP:
        break;
        case APP_PSU_STATE_FAULT:
        break;
        default:
        break;
    }
}

//==========================================================================================================================================================//