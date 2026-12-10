typedef signed char s8;
typedef unsigned char u8;
typedef signed int s32;

typedef struct Fn80083C50Slot {
    s8 id_00;
    u8 pad_01[3];
    s32 weight_04;
    u8 pad_08[4];
} Fn80083C50Slot;

typedef struct Fn80083C50Table {
    Fn80083C50Slot slots[12];
} Fn80083C50Table;

extern Fn80083C50Table board_step_candidates;

extern void battle_board_collect_candidates(s32 index, Fn80083C50Slot *slots, s32 mode);
extern s32 battle_piece_validate_candidate(s32 index, s32 value);

s32 battle_board_pick_first_valid_candidate(s32 index, s32 mode) {
    Fn80083C50Table *table;
    Fn80083C50Slot *slot;
    s32 value;
    s32 i;

    table = &board_step_candidates;
    slot = table->slots;
    for (i = 0; i < 12; i++) {
        slot[i].weight_04 = 0x7F;
        slot[i].id_00 = -1;
    }
    battle_board_collect_candidates(index, slot, mode);
    value = slot->id_00;
    do {
        if (battle_piece_validate_candidate(index, value) != 0) {
            return value;
        }
        slot++;
        value = slot->id_00;
    } while (value != -1);
    return -1;
}
