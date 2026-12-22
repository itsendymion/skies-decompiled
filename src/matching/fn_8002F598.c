typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleStateFlagsAllSetForRowMasks {
    u32 masks[3][10];
} BattleStateFlagsAllSetForRowMasks;

typedef struct BattleStateFlagsAllSetForRowState {
    u8 pad_00[0x194];
    u32 flags_194[10];
} BattleStateFlagsAllSetForRowState;

extern const BattleStateFlagsAllSetForRowMasks battle_row_flag_masks;
extern BattleStateFlagsAllSetForRowState battle_state;

static inline s32 fn_8002F598_scan(BattleStateFlagsAllSetForRowMasks masks, s8 index) {
    u32 *mask = masks.masks[index];
    s8 count = 0;

    for (; count < 10; count++) {
        if ((battle_state.flags_194[count] & *mask) == 0) {
            break;
        }
        mask++;
    }
    return count >= 10;
}

s32 battle_state_flags_all_set_for_row(s8 index) {
    return fn_8002F598_scan(battle_row_flag_masks, index);
}
