#include "soft_timer.h"
#include "event.h"
#include <string.h>

static soft_timer_t soft_timers[MAX_SOFTTIMERS];
static volatile uint32_t sys_ms = 0;

void soft_timer_init(void){
    memset(soft_timers, 0, sizeof(soft_timers));
}

int soft_timer_start(uint8_t id, uint32_t timeout_ms, uint32_t period_ms)
{
    for (int i = 0; i < MAX_SOFTTIMERS; i++) {
        if (soft_timers[i].active && soft_timers[i].id == id) {
            soft_timers[i].timeout_ms = timeout_ms;
            soft_timers[i].period_ms = period_ms;
            return i;
        }
    }
    for (int i = 0; i < MAX_SOFTTIMERS; i++) {
        if (!soft_timers[i].active) {
            soft_timers[i].active = true;
            soft_timers[i].id = id;
            soft_timers[i].timeout_ms = timeout_ms;
            soft_timers[i].period_ms = period_ms;
            return i;
        }
    }
    return -1;
}


void soft_timer_stop(uint8_t id)
{
    for(int i=0;i<MAX_SOFTTIMERS;i++)
	{
        if(soft_timers[i].active && soft_timers[i].id==id)
            soft_timers[i].active = false;
    }
}

void soft_timers_tick(void)
{
    for (int i = 0; i < MAX_SOFTTIMERS; i++) {
        if (!soft_timers[i].active) continue;
        if (--soft_timers[i].timeout_ms == 0) {
            event_t e = { .id = EVT_TIMEOUT, .param = soft_timers[i].id };
            evt_push(&e);
            if (soft_timers[i].period_ms)
                soft_timers[i].timeout_ms = soft_timers[i].period_ms;
            else
                soft_timers[i].active = false;
        }
    }
}
