
//==============================================================================================================================//

#ifndef __BUTTONS_H_
#define __BUTTONS_H_

//==============================================================================================================================//
typedef enum
{
    
    BT_UP_ID = 0U,
    BT_DOWN_ID,
    BT_LEFT_ID,
    BT_RIGHT_ID ,
    BT_OUT_ENABLE_ID,
    BT_CC_CV_ID

}btn_event_id_types_t;

typedef enum
{
    BUTTON_SHORT_PRESS = 0U,
    BUTTON_LONG_PRESS
}button_press_types_t;

typedef enum
{
    BUTTON_PRESSED = 0U,
    BUTTON_RELEASE
}button_state_types_t;

typedef struct buttons
{
    btn_event_id_types_t id;
    button_press_types_t press_type;
}btn_event_data_t;

void buttons_init(void);
void buttons_update(void);
void buttons_1ms_clock(void);
void buttons_deinit(void);

//==============================================================================================================================//

#endif