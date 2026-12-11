typedef signed char s8;
typedef signed int s32;

typedef struct BattleSlotsAnyStateAboveReferenceRecord {
    char pad_00[0x1C];
    s32 field_1C;
} BattleSlotsAnyStateAboveReferenceRecord;

typedef struct BattleSlotsAnyStateAboveReferenceState {
    s8 index_00;
    char pad_01[0x43];
    s32 flags_44;
} BattleSlotsAnyStateAboveReferenceState;

typedef struct BattleSlotsAnyStateAboveReferenceMiddle {
    char pad_00[0x4C];
    BattleSlotsAnyStateAboveReferenceState *state_4C;
} BattleSlotsAnyStateAboveReferenceMiddle;

typedef struct BattleSlotsAnyStateAboveReferenceRoot {
    char pad_00[0x24];
    BattleSlotsAnyStateAboveReferenceMiddle *middle_24;
} BattleSlotsAnyStateAboveReferenceRoot;

extern BattleSlotsAnyStateAboveReferenceRecord *battle_members[];
extern BattleSlotsAnyStateAboveReferenceRoot *battle_character_find_by_id(s32 index);

s32 battle_slots_any_state_above_reference(s8 mode)
{
    s32 start;
    s8 end;
    s32 start_temp;
    s8 end_temp;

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
        BattleSlotsAnyStateAboveReferenceRoot *root = battle_character_find_by_id(start);

        if (root != 0) {
            BattleSlotsAnyStateAboveReferenceState *state = root->middle_24->state_4C;

            if ((state->flags_44 & 0x00044E80) >
                (battle_members[state->index_00]->field_1C & 0x00044E80)) {
                return 1;
            }
        }
    }

    return 0;
}
