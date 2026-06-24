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
    bool          active;
    bool          periodic;
    uint32_t      period_ms;
    uint32_t      deadline_ms;
    st_timer_cb_t callback;
} st_timer_t;

/*******************************************************************************
 * Function declarations
 ******************************************************************************/
void      st_timers_init(uint32_t current_time_ms);
int       st_timer_create(uint32_t period_ms, bool periodic, st_timer_cb_t cb);
void      st_timer_delete(int id);
void      st_timer_process(uint32_t current_time_ms);
uint32_t  st_timer_get_next_deadline_ms(void);
bool      st_timers_has_active(void);

#endif /* SOFT_TIMERS_H */