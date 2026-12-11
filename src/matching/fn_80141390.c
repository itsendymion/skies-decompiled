typedef signed char s8;
typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;

typedef struct ShipCommandListCursorStepState {
    u8 pad_00[3];
    s8 selection_03;
    u8 pad_04[7];
    s8 moving_0B;
} ShipCommandListCursorStepState;

typedef struct ShipCommandListCursorStepPad {
    u32 held_00;
    u8 pad_04[4];
    u32 pressed_08;
} ShipCommandListCursorStepPad;

extern ShipCommandListCursorStepPad *pad_record_table[];

/* Caller-side view: the party stats bytes read below are signed. */
extern s8 *ship_party_record(void);
extern int ship_command_wheel_is_in_mode(void);
extern s32 ship_list_cursor_step(s32 value);
extern void ship_command_wheel_set_rotation_step(int delta);
extern void ship_command_wheel_set_mode_second(int sound);
extern void ship_command_wheel_set_mode(u8 value);
extern u8 *sound_effect_play(s32 priority, s8 index, s8 variant);

static inline int valid_flag(int index) {
    int valid;

    valid = 0;
    if (index >= 0 && index < 22) {
        valid = 1;
    }
    return valid;
}

static inline int flag_enabled(int index) {
    int result;
    s8 *stats;

    result = 0;
    stats = ship_party_record() + 0x238;
    if (stats != 0 && valid_flag(index)) {
        result = (*(u32 *)(stats + 0x58) & (1u << index)) != 0;
    }
    return result;
}

static inline int count_flags(void) {
    int count;
    int i;

    count = 0;
    for (i = 0; i < 22; i++) {
        if (flag_enabled(i)) {
            count++;
        }
    }
    return count;
}

static inline int has_flags(void) {
    int result;
    s8 *stats;

    result = 0;
    stats = ship_party_record() + 0x238;
    if (stats != 0 && stats[0x11] >= 2) {
        if (count_flags() > 0) {
            result = 1;
        }
    }
    return result;
}

static inline int valid_special(s8 *stats) {
    int valid;

    valid = 0;
    if (stats != 0 && stats[0xFC] >= 0) {
        valid = 1;
    }
    return valid;
}

static inline int special_kind(void) {
    int kind;
    s8 *stats;

    stats = ship_party_record() + 0x238;
    kind = 4;
    if (valid_special(stats)) {
        kind = stats[0xFC];
    }
    return kind;
}

static inline int is_special(void) {
    int result;

    result = 0;
    if (valid_special(ship_party_record() + 0x238)) {
        if (special_kind() == 3) {
            result = 1;
        }
    }
    return result;
}

/* Highest selectable row: 7 with any unlocked flag, 6 for special kind 3, else 5. */
static inline int maximum_selection(void) {
    if (has_flags()) {
        return 7;
    }
    if (is_special()) {
        return 6;
    }
    return 5;
}

int ship_command_list_cursor_step(ShipCommandListCursorStepState *state) {
    int result;

    result = 9;
    if (ship_command_wheel_is_in_mode() == 0) {
        int previous;

        previous = state->selection_03;
        state->selection_03 = ship_list_cursor_step(previous);
        if (state->selection_03 != previous) {
            ship_command_wheel_set_rotation_step((s8)(previous - state->selection_03));
            ship_command_wheel_set_mode_second(3);
            state->moving_0B = 1;
            sound_effect_play(15, 1, 15);
        } else {
            int maximum;

            maximum = maximum_selection();
            if (state->moving_0B == 1 &&
                (state->selection_03 == 0 || maximum == state->selection_03 ||
                 (pad_record_table[0]->held_00 & 15) == 0)) {
                ship_command_wheel_set_mode(1);
                state->moving_0B = 0;
            }
            if (pad_record_table[0]->pressed_08 & 0x200) {
                result = 8;
            } else if (pad_record_table[0]->pressed_08 & 0x100) {
                result = state->selection_03;
            }
        }
    }
    return result;
}
