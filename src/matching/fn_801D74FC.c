typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct ControllerUpdateDirectionsPad {
    u32 held_00;
    u32 notHeld_04;
    u32 pressed_08;
    u32 released_0C;
    s16 triggerRight_10;
    s16 triggerLeft_12;
    s16 stickX_14;
    s16 stickY_16;
    s16 substickX_18;
    s16 substickY_1A;
} ControllerUpdateDirectionsPad;

extern ControllerUpdateDirectionsPad pad_records[4];
extern ControllerUpdateDirectionsPad *pad_record_table[6];
extern ControllerUpdateDirectionsPad pad_active_raw_copy;
extern ControllerUpdateDirectionsPad pad_active_copy;
extern s8 pad_button_hold_frames[4][12];
extern s32 active_pad_index;
extern u32 stick_direction_previous;

extern void memcpy(void *destination, const void *source, u32 size);

/* Per-frame pad post-processing: points the pad table at the four game pad
 * records, snapshots the active pad, turns a deflected main stick into
 * d-pad direction bits (1 left, 2 right, 4 down, 8 up) or a held d-pad into
 * stick values, updates the per-button repeat counters and finally points
 * table entry 0 at a snapshot of the active pad. */

void controller_update_directions(void)
{
    ControllerUpdateDirectionsPad *pad;
    u32 direction;
    u32 held;
    u32 mask;
    s8 *count;
    s32 n;
    s32 i;

    pad_record_table[0] = &pad_records[0];
    pad_record_table[1] = &pad_records[1];
    pad_record_table[2] = &pad_records[2];
    pad_record_table[3] = &pad_records[3];
    memcpy(&pad_active_raw_copy, pad_record_table[active_pad_index], sizeof(ControllerUpdateDirectionsPad));
    pad_record_table[5] = &pad_active_raw_copy;

    direction = 0;
    pad = pad_record_table[active_pad_index];
    if (pad->stickX_14 != 0 || pad->stickY_16 != 0) {
        if ((pad->stickX_14 < 0 ? -pad->stickX_14 : pad->stickX_14) > 0x40) {
            /* 1 when pushed left, 2 when pushed right. */
            direction = (pad->stickX_14 >> 31) + 2;
        }
        if ((pad->stickY_16 < 0 ? -pad->stickY_16 : pad->stickY_16) > 0x40) {
            direction |= pad->stickY_16 < 0 ? 8 : 4;
        }
    } else {
        if (pad->stickX_14 == 0) {
            if (pad->held_00 & 2) {
                pad->stickX_14 = 0x7F;
            } else if (pad->held_00 & 1) {
                pad->stickX_14 = -0x80;
            }
        }
        if (pad->stickY_16 == 0) {
            if (pad->held_00 & 8) {
                pad->stickY_16 = -0x80;
            } else if (pad->held_00 & 4) {
                pad->stickY_16 = 0x7F;
            }
            if (pad->stickX_14 != 0 && pad->stickY_16 != 0) {
                pad->stickX_14 = pad->stickX_14 < 0 ? -0x5B : 0x5A;
                pad->stickY_16 = pad->stickY_16 < 0 ? -0x5B : 0x5A;
            }
        }
    }

    if (direction != 0) {
        pad->held_00 &= 0xFFFFFFF0;
        pad->pressed_08 &= 0xFFFFFFF0;
        pad->released_0C &= 0xFFFFFFF0;
        pad->held_00 |= direction;
        pad->notHeld_04 = ~pad->held_00;
        pad->pressed_08 |= direction ^ (stick_direction_previous & direction);
        pad->released_0C |= stick_direction_previous & ~direction;
    }
    stick_direction_previous = direction;

    i = 0;
    do {
        held = pad_record_table[i]->held_00;
        count = pad_button_hold_frames[i];
        n = 12;
        mask = 1;

        do {
            if (held & mask) {
                if (*count < 0x7F) {
                    (*count)++;
                }
            } else {
                *count = 0;
            }
            n--;
            mask <<= 1;
            count++;
        } while (n > 0);
        i++;
    } while (i < 4);

    memcpy(&pad_active_copy, pad_record_table[active_pad_index], sizeof(ControllerUpdateDirectionsPad));
    pad_record_table[0] = &pad_active_copy;
}
