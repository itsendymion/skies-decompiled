#include "musyx_dspctrl_types.h"

u32 fn_8027C664(u16 *dsp_volume, u16 *dsp_delta, u16 *last_volume, u16 target_volume,
                u16 *reset_flags, u16 reset_mask)
{
    s16 difference;
    s16 steps;

    if (target_volume != *last_volume) {
        difference = (s16)target_volume - (s16)*last_volume;
        if ((s16)difference >= 32 && (s16)difference < 160) {
            steps = (s16)difference >> 5;
            if ((s16)steps < 5) {
                reset_flags[steps] |= reset_mask;
            }

            *dsp_delta = 1;
            *last_volume += steps << 5;
            return 1;
        }

        if (-32 >= (s16)difference && -160 < (s16)difference) {
            steps = -(s16)difference >> 5;
            if (steps < 5) {
                reset_flags[steps] |= reset_mask;
            }

            *dsp_delta = 0xFFFF;
            *last_volume -= steps << 5;
            return 1;
        }

        if (target_volume == 0 && (s16)difference > -32) {
            *dsp_volume = *last_volume = 0;
        }
    }

    *dsp_delta = 0;
    return 0;
}
