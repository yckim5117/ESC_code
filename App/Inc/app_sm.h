#ifndef APP_SM_H
#define APP_SM_H

typedef enum {
    APP_STATE_DISARMED = 0,
    APP_STATE_ARMING,
    APP_STATE_RUNNING,
    APP_STATE_FAULT
} AppState_t;

void       AppSM_Init(void);
void       AppSM_Update(void);
AppState_t AppSM_GetState(void);

#endif /* APP_SM_H */
