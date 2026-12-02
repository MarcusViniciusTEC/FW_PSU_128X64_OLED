

#ifndef __HMI_DASH_H__
#define __HMI_DASH_H__

#include "button.h"
#include "main.h"

typedef enum
{
    HMI_DASH_OUT_OFF,
    HMI_DASH_OUT_ON
}hmi_dash_out_status_t;

void hmi_dash_init(void);
void hmi_dash_1ms_clock(void);
void hmi_dash_update(void);
void hmi_dash_button(btn_event_data_t btn_data);

uint16_t hmi_dash_get_current_set(void);
uint16_t hmi_dash_get_voltage_set(void);

hmi_dash_out_status_t hmi_dash_get_out_status(void);

#endif