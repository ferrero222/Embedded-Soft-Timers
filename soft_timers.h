/*******************************************************************************
 * soft_timers.h - Software timer library over single hardware timer
 ******************************************************************************/
#ifndef SOFT_TIMERS_H
#define SOFT_TIMERS_H

#include <stdint.h>
#include <stdbool.h>

/*******************************************************************************
 * Local type definitions ('typedef')
 ******************************************************************************/
typedef void (*st_timer_cb_t)(void);

typedef struct {
  bool active;
  bool periodic;
  uint32_t period_ms;
  uint32_t deadline_ms;
  st_timer_cb_t callback;
} st_timer_t;

/*******************************************************************************
 * Function declarations
 ******************************************************************************/
/*******************************************************************************
 ** \brief  Initialize timer manager with current time
 ******************************************************************************/
void st_timers_init(uint32_t current_time_ms);

/*******************************************************************************
 ** \brief  Create a new software timer
 ** \param  period_ms - Timer period in milliseconds
 ** \param  periodic  - true for periodic, false for one-shot
 ** \param  cb        - Callback function
 ** \retval Timer ID (0 to ST_MAX_TIMERS-1) or -1 if no free slots
 ******************************************************************************/
int st_timer_create(uint32_t period_ms, bool periodic, st_timer_cb_t cb);

/*******************************************************************************
 ** \brief  Delete a timer
 ** \param  id - Timer ID returned by st_timer_create
 ******************************************************************************/
void st_timer_delete(int id);

/*******************************************************************************
 ** \brief  Process all timers (call after wake-up or from ISR)
 ** \param  current_time_ms - Current time in milliseconds
 ******************************************************************************/
void st_timer_process(uint32_t current_time_ms);

/*******************************************************************************
 ** \brief  Get time until next timer expires (for RTC setup)
 ** \retval Milliseconds until next deadline, or 0 if no active timers
 ******************************************************************************/
uint32_t st_timer_get_next_deadline_ms(void);

/*******************************************************************************
 ** \brief  Check if there are any active timers
 ** \retval true if at least one timer is active
 ******************************************************************************/
bool st_timers_has_active(void);

#endif /* SOFT_TIMERS_H */