typedef signed short s16;
typedef unsigned int u32;

typedef struct BattleTargetClassifyRecordFlagsState {
    char pad_00[0x8e];
    s16 result;
    s16 index;
} BattleTargetClassifyRecordFlagsState;

typedef struct BattleTargetClassifyRecordFlagsRecord {
    char pad_00[0x1c];
    u32 flags;
} BattleTargetClassifyRecordFlagsRecord;

extern BattleTargetClassifyRecordFlagsState* battle_cut_record;
extern BattleTargetClassifyRecordFlagsRecord* battle_members[];

/*
 * Classify the current battle target's record flags into
 * battle_cut_record->result (+0x8E); the first matching bit wins, else -1.
 */
void battle_target_classify_record_flags(void) {
    BattleTargetClassifyRecordFlagsState* state = battle_cut_record;
    u32 flags = battle_members[state->index]->flags;

    if (flags & 0x4000) {
        state->result = 3;
        return;
    }

    if (flags & 0x800) {
        state->result = 5;
        return;
    }

    if (flags & 0x400) {
        state->result = 4;
        return;
    }

    if (flags & 0x200) {
        state->result = 6;
        return;
    }

    if (flags & 0x1000) {
        state->result = 7;
        return;
    }

    if (flags & 0x80) {
        state->result = 1;
        return;
    }

    state->result = -1;
}
