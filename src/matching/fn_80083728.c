typedef signed char s8;
typedef signed short s16;
typedef unsigned char u8;

typedef struct BattlePieceValidateCandidateState {
    char pad_00[0x0E];
    u8 field_0E;
    char pad_0F[0x07];
    u8 field_16;
} BattlePieceValidateCandidateState;

typedef struct BattlePieceValidateCandidateObject {
    char pad_00[0x24];
    BattlePieceValidateCandidateState *state;
} BattlePieceValidateCandidateObject;

typedef struct BattlePieceValidateCandidateRecord {
    char pad_00[0xAE];
    s16 flags_AE;
} BattlePieceValidateCandidateRecord;

extern BattlePieceValidateCandidateObject *battle_piece_tasks[];
extern BattlePieceValidateCandidateRecord *battle_members[];

extern int battle_slot_is_able(s8 value);
extern int battle_piece_touches(int index, int value);
extern int battle_board_find_adjacent_cell(int index, int value);
extern int battle_piece_can_reach(int index, int value);

int battle_piece_validate_candidate(int index, int value)
{
    BattlePieceValidateCandidateState *state;

    state = battle_piece_tasks[index]->state;
    state->field_16 = 0;
    if (battle_slot_is_able((s8)value) == 0) {
        return 0;
    }

    if (battle_piece_touches(index, value) != 0) {
        state->field_16 = 1;
        return 1;
    }

    if (battle_board_find_adjacent_cell(index, value) == 0) {
        return 0;
    }

    if ((battle_members[index]->flags_AE & 1) == 0) {
        return 0;
    }

    if (battle_piece_touches(index, value) != 0) {
        state->field_16 = 2;
        return 2;
    }

    if (battle_piece_can_reach(index, value) != 0) {
        state->field_16 = 4;
        return 4;
    }

    state->field_0E = 0;
    if (battle_piece_can_reach(index, value) != 0) {
        state->field_16 = 4;
        return 4;
    }

    return 0;
}
