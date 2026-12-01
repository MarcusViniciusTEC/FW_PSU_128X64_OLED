
#ifndef __ADC_H__
#define __ADC_H__


#include "stdint.h"


typedef struct
{
  uint32_t val;
  uint32_t val_mod;
  uint32_t length;
} avg_data_type;

void adc_init(void);
void adc_update(void);
void adc_sc(uint32_t ch);
void adc_tc(uint32_t ch);
void adc_eoc(uint32_t ch, uint16_t value);


void     avg_init(volatile avg_data_type *pavg, uint32_t length);
void     avg_rst(volatile avg_data_type *pavg);
uint32_t avg_calc(volatile avg_data_type *pavg, uint32_t sample);

#endif