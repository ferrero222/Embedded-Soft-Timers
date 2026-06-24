/*******************************************************************************
 * soft_timers.c - Software timer library implementation
 ******************************************************************************/
#include "soft_timers.h"

/*******************************************************************************
 * Local pre-processor symbols/macros ('#define')
 ******************************************************************************/
#define ST_MAX_TIMERS 8

/*******************************************************************************
 * Local variable definitions ('static')
 ******************************************************************************/
static st_timer_t s_timers[ST_MAX_TIMERS];
static uint32_t   s_current_time_ms = 0;

/*******************************************************************************
 * Function implementation - global ('extern') and local ('static')
 ******************************************************************************/

/*******************************************************************************
 ** \brief  Initialize timer manager with current time
 ******************************************************************************/
void st_timers_init(uint32_t current_time_ms)
{
    s_current_time_ms = current_time_ms;
    for (int i = 0; i < ST_MAX_TIMERS; i++) {
        s_timers[i].active = false;
    }
}

/*******************************************************************************
 ** \brief  Create a new software timer
 ** \param  period_ms - Timer period in milliseconds
 ** \param  periodic  - true for periodic, false for one-shot
 ** \param  cb        - Callback function
 ** \retval Timer ID (0 to ST_MAX_TIMERS-1) or -1 if no free slots
 ******************************************************************************/
int st_timer_create(uint32_t period_ms, bool periodic, st_timer_cb_t cb)
{
    for (int i = 0; i < ST_MAX_TIMERS; i++) {
        if (!s_timers[i].active) {
            s_timers[i].active = true;
            s_timers[i].periodic = periodic;
            s_timers[i].period_ms = period_ms;
            s_timers[i].deadline_ms = s_current_time_ms + period_ms;
            s_timers[i].callback = cb;
            return i;
        }
    }
    return -1;
}

/*******************************************************************************
 ** \brief  Delete a timer
 ** \param  id - Timer ID returned by st_timer_create
 ******************************************************************************/
void st_timer_delete(int id)
{
    if (id >= 0 && id < ST_MAX_TIMERS) {
        s_timers[id].active = false;
    }
}

/*******************************************************************************
 ** \brief  Process all timers (call after wake-up or from ISR)
 ** \param  current_time_ms - Current time in milliseconds
 ******************************************************************************/
void st_timer_process(uint32_t current_time_ms)
{
    s_current_time_ms = current_time_ms;

    for (int i = 0; i < ST_MAX_TIMERS; i++) {
        if (s_timers[i].active && s_current_time_ms >= s_timers[i].deadline_ms) {
            // Timer expired - call callback
            if (s_timers[i].callback) {
                s_timers[i].callback();
            }

            // Handle periodic/one-shot
            if (s_timers[i].periodic) {
                s_timers[i].deadline_ms = s_current_time_ms + s_timers[i].period_ms;
            } else {
                s_timers[i].active = false;
            }
        }
    }
}

/*******************************************************************************
 ** \brief  Get time until next timer expires (for RTC setup)
 ** \retval Milliseconds until next deadline, or 0 if no active timers
 ******************************************************************************/
uint32_t st_timer_get_next_deadline_ms(void)
{
    uint32_t nearest = UINT32_MAX;
    bool found = false;

    for (int i = 0; i < ST_MAX_TIMERS; i++) {
        if (s_timers[i].active) {
            if (s_timers[i].deadline_ms < nearest) {
                nearest = s_timers[i].deadline_ms;
                found = true;
            }
        }
    }

    if (!found) {
        return 0;
    }

    // Calculate delta from current time
    uint32_t delta = nearest - s_current_time_ms;
    return (delta == 0) ? 1 : delta;
}

/*******************************************************************************
 ** \brief  Check if there are any active timers
 ** \retval true if at least one timer is active
 ******************************************************************************/
bool st_timers_has_active(void)
{
    for (int i = 0; i < ST_MAX_TIMERS; i++) {
        if (s_timers[i].active) {
            return true;
        }
    }
    return false;
}