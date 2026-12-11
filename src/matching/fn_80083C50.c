typedef signed char s8;
typedef unsigned char u8;
typedef signed int s32;

typedef struct BattleBoardPickFirstValidCandidateSlot {
    s8 id_00;
    u8 pad_01[3];
    s32 weight_04;
    u8 pad_08[4];
} BattleBoardPickFirstValidCandidateSlot;

typedef struct BattleBoardPickFirstValidCandidateTable {
    BattleBoardPickFirstValidCandidateSlot slots[12];
} BattleBoardPickFirstValidCandidateTable;

extern BattleBoardPickFirstValidCandidateTable board_step_candidates;

extern void battle_board_collect_candidates(s32 index, BattleBoardPickFirstValidCandidateSlot *slots, s32 mode);
extern s32 battle_piece_validate_candidate(s32 index, s32 value);

s32 battle_board_pick_first_valid_candidate(s32 index, s32 mode) {
    BattleBoardPickFirstValidCandidateTable *table;
    BattleBoardPickFirstValidCandidateSlot *slot;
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
