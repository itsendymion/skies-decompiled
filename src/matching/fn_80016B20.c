typedef signed char s8;
typedef signed int s32;

typedef struct BattleSlotsAnyMaskedStateSetRecord {
    char pad_00[0x1C];
    s32 field_1C;
} BattleSlotsAnyMaskedStateSetRecord;

typedef struct BattleSlotsAnyMaskedStateSetState {
    s8 index_00;
} BattleSlotsAnyMaskedStateSetState;

typedef struct BattleSlotsAnyMaskedStateSetInner {
    char pad_00[0x4C];
    BattleSlotsAnyMaskedStateSetState *state_4C;
} BattleSlotsAnyMaskedStateSetInner;

typedef struct BattleSlotsAnyMaskedStateSetRoot {
    char pad_00[0x24];
    BattleSlotsAnyMaskedStateSetInner *inner_24;
} BattleSlotsAnyMaskedStateSetRoot;

extern BattleSlotsAnyMaskedStateSetRecord *battle_members[];
extern BattleSlotsAnyMaskedStateSetRoot *battle_character_find_by_id(s32 index);

s32 battle_slots_any_masked_state_set(s8 mode)
{
    s32 start;
    s8 end;
    s32 start_temp;
    s8 end_temp;
    s32 value;

    switch (mode) {
    case 0:
        start_temp = 0;
        end_temp = 4;
        break;
    case 1:
        start_temp = 4;
        end_temp = 12;
        break;
    case 2:
        start_temp = 0;
        end_temp = 12;
        break;
    default:
        return 0;
    }

    start = start_temp;
    end = end_temp;

    for (; (s8)start < end; start++) {
        BattleSlotsAnyMaskedStateSetRoot *root = battle_character_find_by_id(start);

        if (root != 0) {
            BattleSlotsAnyMaskedStateSetState *state = root->inner_24->state_4C;

            if (state->index_00 < 12) {
                value = battle_members[state->index_00]->field_1C & 0x80;
            } else {
                value = 0;
            }
            if (value != 0) {
                return 1;
            }
            if (state->index_00 < 12) {
                value = battle_members[state->index_00]->field_1C & 0x40000;
            } else {
                value = 0;
            }
            if (value != 0) {
                return 1;
            }
        }
    }

    return 0;
}
