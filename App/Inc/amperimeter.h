


#ifndef __AMPERIMETER_H__
#define __AMPERIMETER_H__

#include "main.h"


void amperimeter_init(void);
void amperimeter_update(void);
uint16_t amperimeter_get_miliampere(void);
void amperimeter_adc_eoc(uint32_t ch, uint16_t value);

#endif