

#ifndef __VOLTMETER_H__
#define __VOLTMETER_H__

#include "main.h"

//==========================================================================================================================================================//

void voltmeter_init(void);
void voltmeter_update(void);
void voltmter_adc_eoc(uint32_t ch, uint16_t value);
uint16_t voltmeter_get_voltage(void);

//==========================================================================================================================================================//

#endif