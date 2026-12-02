

//==========================================================================================================================================================//

#include "dac.h"

extern TIM_HandleTypeDef htim4;
#define DAC_MAX_VALUE    8000U

//==========================================================================================================================================================//

void dac_init(void);
void dac_set (dac_channel_t channel, uint16_t value);
uint16_t dac_get_max_value(void);

//==========================================================================================================================================================//


uint16_t dac_get_max_value(void)
{
    return ((uint16_t)(DAC_MAX_VALUE));
}

//==========================================================================================================================================================//

void dac_init(void)
{
    HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_1);
    HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_2);

    __HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_1, 0);
    __HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_2, 0);
}

//==========================================================================================================================================================//

void dac_set(dac_channel_t channel, uint16_t value)
{
    if(value > DAC_MAX_VALUE)
    {
        value = DAC_MAX_VALUE;
    }

    switch(channel)
    {
        case DAC_CHANNEL_CURRENT:
            __HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_2, value);
        break;
        case DAC_CHANNEL_VOLTAGE:
            __HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_1, value);
        break;
        default:
        break;
    }
}
//==========================================================================================================================================================//
