typedef signed short s16;
typedef unsigned int u32;

typedef struct {
    char pad_00[0x08];
    u32 flags_08;
    char pad_0C[0x0C];
} IndexedEntry;

typedef struct {
    char pad_00[0x06];
    s16 state_06;
    s16 state_08;
    char pad_0A[0x16];
    s16 state_20;
    char pad_22[0x04];
    s16 state_26;
    char pad_28[0xB4];
    IndexedEntry *entries_DC;
    char pad_E0[0x0C];
    u32 flags_EC;
} State;

int battle_character_must_change_motion(State *state, s16 entry_index, s16 expected_state_06, s16 expected_state_08) {
    int result = 0;

    if (state->state_06 == 0x1E) {
        switch (state->state_08) {
        case 0x23:
            switch (state->state_26) {
            case 1:
            case 3:
                switch (state->state_20) {
                case 0:
                case 2:
                    result = 1;
                    break;
                default:
                    break;
                }
                break;
            default:
                break;
            }
            break;
        case 0x24:
        case 0x25:
            if (state->state_08 != expected_state_08) {
                result = 1;
            }
            break;
        default:
            break;
        }
    }

    if (state->state_06 != expected_state_06) {
        if (expected_state_06 == 0x10 || expected_state_06 == 0x17) {
            if (state->state_06 != 0x18) {
                result = 1;
            }
        } else {
            result = 1;
        }
    }

    if ((state->entries_DC[entry_index].flags_08 & 0x04000000) != 0) {
        int valid;

        switch (expected_state_06) {
        case 4:
        case 5:
        case 8:
        case 9:
        case 10:
            valid = 1;
            break;
        default:
            valid = 0;
            break;
        }

        if (valid == 0) {
            result = 1;
        }
    }

    if ((state->entries_DC[entry_index].flags_08 & 0x01000000) != 0 &&
        (state->flags_EC & 0x00020000) != 0) {
        result = 1;
    }

    return result;
}
