
//==========================================================================================================================================================//

#include "adc.h"
#include "voltmeter.h"
#include "amperimeter.h"
//==========================================================================================================================================================//

void adc_init(void);
void adc_update(void);

//==========================================================================================================================================================//

#include "main.h"
#include "stm32f1xx_hal.h"
#include "stm32f1xx_hal_adc.h"

extern ADC_HandleTypeDef hadc1;

//==========================================================================================================================================================//

typedef struct
{
  uint32_t current_channel;
  uint32_t current_mask;
  uint32_t pending_mask;

} adc_data_t;

//==========================================================================================================================================================//

volatile adc_data_t adc_data = {0};

//==========================================================================================================================================================//

void adc_sc(uint32_t ch);
void adc_tc(uint32_t ch);
void adc_eoc(uint32_t ch, uint16_t value);

//==========================================================================================================================================================//

void adc_init(void)
{
    HAL_ADCEx_Calibration_Start(&hadc1);
}

//==========================================================================================================================================================//

void adc_sc(uint32_t ch)
{
  int mask;

    mask = 1 << ch;

    if((mask & 0xFFFF) != 0)
    {
        uint32_t aux;

       __disable_irq();

        aux = adc_data.pending_mask;

        if(aux == 0)
        {
            adc_data.current_channel = ch;
            adc_data.current_mask = mask;
        }
            adc_data.pending_mask |= mask;
            
            __enable_irq();

        if(aux == 0)
        {
            adc_tc(ch);
        }
    }

}

//==========================================================================================================================================================//

void adc_tc(uint32_t ch)
{
    HAL_StatusTypeDef status;
    ADC_ChannelConfTypeDef sConfig = {0};

    sConfig.Channel      = ch;
    sConfig.Rank         = ADC_REGULAR_RANK_1;
    sConfig.SamplingTime = ADC_SAMPLETIME_71CYCLES_5;

    status = HAL_ADC_ConfigChannel(&hadc1, &sConfig);

    if(status == HAL_OK)
    {
        if(HAL_ADC_Start_IT(&hadc1) != HAL_OK)
        {
            Error_Handler();
        }
    }
    else
    {
        Error_Handler();
    }
}

//==========================================================================================================================================================//

void adc_eoc(uint32_t ch, uint16_t value)
{
    voltmter_adc_eoc(ch, value);
    amperimeter_adc_eoc(ch,value);
}

//==========================================================================================================================================================//

void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *hadc)
{
    uint16_t adc_raw;

    if(hadc->Instance == ADC1)
    {
        adc_data.pending_mask &= ~adc_data.current_mask;

        adc_raw = hadc1.Instance->DR;

        adc_eoc(adc_data.current_channel, adc_raw);

        while(adc_data.pending_mask != 0)
        {
            adc_data.current_mask <<= 1;
            adc_data.current_channel++;

            if((adc_data.current_mask & 0xFFFF) == 0)
            {
                adc_data.current_mask = 1;
                adc_data.current_channel = 0;
            }

            if((adc_data.pending_mask & adc_data.current_mask) != 0)
            {
                adc_tc(adc_data.current_channel);
                break;
            }
        }
    }
}

//==========================================================================================================================================================//

void avg_init(volatile avg_data_type *pavg, uint32_t length)
{
  pavg->length = length;
  avg_rst(pavg);
}

//==========================================================================================================================================================//

void avg_rst(volatile avg_data_type *pavg)
{
  pavg->val = 0;
  pavg->val_mod = 0;
}

//==========================================================================================================================================================//

uint32_t avg_calc(volatile avg_data_type *pavg, uint32_t sample)
{
  pavg->val     *= (pavg->length - 1);
  pavg->val     += sample;
  pavg->val     += pavg->val_mod;
  pavg->val_mod  = pavg->val % pavg->length;
  pavg->val     /= pavg->length;

  return pavg->val;
}

//==========================================================================================================================================================//

void adc_update(void)
{

}

//==========================================================================================================================================================//