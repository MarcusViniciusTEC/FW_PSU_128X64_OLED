

#ifndef __HMI_DASH_H__
#define __HMI_DASH_H__

#include "button.h"

void hmi_dash_init(void);
void hmi_dash_1ms_clock(void);
void hmi_dash_update(void);
void hmi_dash_button(btn_event_data_t btn_data);

#endif