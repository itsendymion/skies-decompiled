typedef signed short s16;
typedef unsigned int u32;

typedef struct Fn80065608State {
    char pad_00[0x8e];
    s16 result;
    s16 index;
} Fn80065608State;

typedef struct Fn80065608Record {
    char pad_00[0x1c];
    u32 flags;
} Fn80065608Record;

extern Fn80065608State* battle_cut_record;
extern Fn80065608Record* battle_members[];

/*
 * Classify the current battle target's record flags into
 * battle_cut_record->result (+0x8E); the first matching bit wins, else -1.
 */
void battle_target_classify_record_flags(void) {
    Fn80065608State* state = battle_cut_record;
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
