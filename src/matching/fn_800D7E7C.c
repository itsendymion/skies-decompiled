typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct ControllerRow {
    char pad_00[0x08];
    u32 flags_08;
} ControllerRow;

typedef struct InputRow {
    char pad_00[0x02];
    s8 field_02;
    s8 field_03;
    char pad_04[8];
} InputRow;

extern ControllerRow *pad_record_table[];
extern InputRow pad_button_hold_frames[];
extern u32 button_action_masks[];
extern s32 active_pad_index;
extern void sound_effect_play(s32 arg0, s32 arg1, s32 arg2);

/* State: selection/count at 0/2, selected entry at 4, enabled flags at 12. */
s32 ship_menu_navigate(s16 *state) {
    s32 result = 0;

    if (state[1] > 1) {
        s32 index = active_pad_index;
        u32 flags = pad_record_table[index]->flags_08;
        s32 previous = state[0];

        if ((flags & 8) != 0 || pad_button_hold_frames[index].field_03 > 0x1E) {
            state[0]--;
        } else if ((flags & 4) != 0 || pad_button_hold_frames[index].field_02 > 0x1E) {
            state[0]++;
        }

        if (state[0] < 0) {
            state[0] = state[1] - 1;
        } else if (state[1] <= state[0]) {
            state[0] = 0;
        }

        if (previous != state[0]) {
            sound_effect_play(1, 1, 0);
        }
    }

    {
        s32 index = active_pad_index;
        u32 *masks = button_action_masks;
        u32 flags = pad_record_table[index]->flags_08;

        if ((masks[1] & flags) != 0 || (flags & 0x1000) != 0) {
            result = -1;
        } else if ((masks[0] & flags) != 0) {
            s16 *entry;
            s32 i = 0;
            s32 remaining = state[0];
            entry = state;

            for (;;) {
                if (entry[6] != 0) {
                    if (remaining == 0) {
                        *(s32 *)&state[2] = i;
                    }
                    remaining--;
                }
                i++;
                entry++;
                if (i >= 3) {
                    break;
                }
            }
            result = 1;
            sound_effect_play(1, 1, 2);
        } else {
            result = 0;
        }
    }

    return result;
}
