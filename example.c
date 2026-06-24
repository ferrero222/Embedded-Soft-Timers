/*******************************************************************************
 * example.c - Usage example of soft_timers library with CH58x RTC
 ******************************************************************************/
#include "CH58x_common.h"
#include "soft_timers.h"

/*******************************************************************************
 * Timer callbacks
 ******************************************************************************/
static void on_3sec(void)
{
    // Poll accelerometer every 3 seconds
    GPIOA_SetBits(GPIO_Pin_6);  // LED ON
    mDelaymS(10);
    GPIOA_ResetBits(GPIO_Pin_6); // LED OFF
}

static void on_30sec(void)
{
    // Write to external flash every 30 seconds
    // flash_write_buffer();
}

/*******************************************************************************
 * RTC interrupt handler
 ******************************************************************************/
void RTC_IRQHandler(void) __attribute__((interrupt("WCH-Interrupt-fast")));
void RTC_IRQHandler(void)
{
    if (RTC_GetITFlag(RTC_TRIG_EVENT)) {
        RTC_ClearITFlag(RTC_TRIG_EVENT);

        // Get current time from RTC (32768 Hz -> milliseconds)
        uint32_t rtc_cycles = RTC_GetCycle32k();
        uint32_t current_ms = (rtc_cycles * 1000) / 32768;

        // Process all software timers
        st_timer_process(current_ms);

        // Re-arm RTC for next deadline
        uint32_t next_ms = st_timer_get_next_deadline_ms();
        if (next_ms > 0) {
            uint32_t cycles = (next_ms * 32768) / 1000;
            RTC_TRIGFunCfg(cycles);
        }
    }
}

/*******************************************************************************
 * Main
 ******************************************************************************/
int main(void)
{
    SetSysClock(CLK_SOURCE_PLL_60MHz);
    SysTick_Config(FREQ_SYS / 1000);
    GPIOA_ModeCfg(GPIO_Pin_6, GPIO_ModeOut_PP_5mA);

    // Initialize RTC (LSI)
    sys_safe_access_enable();
    R8_CK32K_CONFIG &= ~(RB_CLK_OSC32K_XT | RB_CLK_XT32K_PON);
    R8_CK32K_CONFIG |= RB_CLK_INT32K_PON;
    sys_safe_access_disable();

    Calibration_LSI(Level_64);
    RTC_InitTime(2026, 6, 24, 12, 0, 0);

    // Initialize software timers
    uint32_t initial_ms = (RTC_GetCycle32k() * 1000) / 32768;
    st_timers_init(initial_ms);

    // Create timers
    st_timer_create(3000,  true, on_3sec);   // Every 3 seconds
    st_timer_create(30000, true, on_30sec);  // Every 30 seconds

    // Enable RTC interrupt
    PWR_PeriphWakeUpCfg(ENABLE, RB_SLP_RTC_WAKE, Long_Delay);
    PFIC_EnableIRQ(RTC_IRQn);
    __enable_irq();

    // Arm RTC for first deadline
    uint32_t first_deadline_ms = st_timer_get_next_deadline_ms();
    uint32_t first_cycles = (first_deadline_ms * 32768) / 1000;
    RTC_TRIGFunCfg(first_cycles);

    // Main loop - sleep and wake up
    while (1) {
        SysTick->CTLR &= ~SysTick_CTLR_STE;  // Stop SysTick before sleep
        LowPower_Sleep(RB_PWR_RAM2K | RB_PWR_RAM30K);
        mDelayuS(30);
        SysTick_Config(FREQ_SYS / 1000);  // Restart SysTick after wake-up
    }
}