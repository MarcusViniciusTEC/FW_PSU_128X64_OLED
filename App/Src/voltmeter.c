

#include "voltmeter.h"
#include "adc.h"
#include "stm32f1xx_hal.h"

//==========================================================================================================================================================//

void voltmeter_init(void);
void voltmeter_update(void);
void voltmter_adc_eoc(uint32_t ch, uint16_t value);
uint16_t voltmeter_get_voltage(void);


typedef struct
{
    avg_data_type avg;
    uint16_t milivolts;
    uint16_t last_milivolts;

    uint16_t current_milivolts;

    uint32_t last_tick;
}voltimeter_data_t;

//==========================================================================================================================================================//

static voltimeter_data_t voltimeter_data = {0};

//==========================================================================================================================================================//

uint16_t voltmeter_get_voltage(void)
{
    return voltimeter_data.current_milivolts;
}

//==========================================================================================================================================================//

void voltmeter_init(void)
{
    avg_init(&voltimeter_data.avg, 30);
}

//==========================================================================================================================================================//

void voltmeter_update(void)
{
    if(HAL_GetTick() - voltimeter_data.last_tick >= 10)
    {
        adc_sc(ADC_CHANNEL_0);
        
        voltimeter_data.last_tick = HAL_GetTick();
    }  

    voltimeter_data.milivolts = ((uint16_t)(voltimeter_data.avg.val * 12));

    if(voltimeter_data.milivolts > 0)
    {
        if((voltimeter_data.milivolts > (voltimeter_data.last_milivolts + 30)) || (voltimeter_data.milivolts < (voltimeter_data.last_milivolts - 30)))
        {
            voltimeter_data.current_milivolts = voltimeter_data.milivolts; 
            voltimeter_data.last_milivolts    = voltimeter_data.milivolts;
        }
    }
}

//==========================================================================================================================================================//

void voltmter_adc_eoc(uint32_t ch, uint16_t value)
{
    if(ch == ADC_CHANNEL_0)
    {
        avg_calc(&voltimeter_data.avg, value);
    }
}

//==========================================================================================================================================================//