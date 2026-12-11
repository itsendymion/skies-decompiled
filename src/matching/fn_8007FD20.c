typedef signed char s8;
typedef signed short s16;
typedef unsigned char u8;
typedef int s32;

typedef struct BattleSlotReleaseUntouchedNested {
    char pad_00[0x6];
    s16 state_06;
} BattleSlotReleaseUntouchedNested;

typedef struct BattleSlotReleaseUntouchedOwner {
    char pad_00[0x4C];
    BattleSlotReleaseUntouchedNested *nested_4C;
} BattleSlotReleaseUntouchedOwner;

typedef struct BattleSlotReleaseUntouchedObject {
    char pad_00[0x24];
    BattleSlotReleaseUntouchedOwner *owner_24;
} BattleSlotReleaseUntouchedObject;

typedef struct BattleSlotReleaseUntouchedRecord {
    char pad_00[0x9];
    u8 field_09;
    char pad_0A[0x6];
} BattleSlotReleaseUntouchedRecord;

extern s32 current_battle_phase;
extern u8 acting_battle_slot;
extern BattleSlotReleaseUntouchedRecord battle_slots[];

s32 battle_resources_ready(void);
s32 battle_move_targeting_code(s32 index);
s32 battle_slot_is_able(s8 index);
BattleSlotReleaseUntouchedObject *battle_character_find_by_id_or_first(s8 index);

s32 battle_slot_release_untouched(s32 index) {
    s32 value;
    s16 state;

    if (current_battle_phase == 4) {
        return 0;
    }

    if (battle_resources_ready() == 1) {
        value = (u8)battle_move_targeting_code(*(s8 *)&acting_battle_slot);
        if (battle_slot_is_able((s8)index) == 0) {
            battle_slots[index].field_09 = 1;
            return 1;
        }

        if (value > 6) {
            state = battle_character_find_by_id_or_first((s8)index)->owner_24->nested_4C->state_06;
            if (state != 0x20 && (state >= 0x20 || state >= 0xE || state < 0xB)) {
                battle_slots[index].field_09 = 1;
                return 1;
            }
        }
    }

    return 0;
}
