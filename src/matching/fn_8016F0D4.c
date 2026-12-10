typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;

typedef struct Entry {
    char pad_00[0x0B];
    u8 field_0B;
    char pad_0C;
    s8 field_0D;
    s8 field_0E;
    char pad_0F[0x09];
    s16 field_18;
    s16 field_1A;
    char pad_1C[0x40];
} Entry;

typedef struct State {
    float value_00;
    char pad_04;
    s8 index_05;
    char pad_06[0x02];
    Entry *entry_08;
    u8 field_0C;
    char pad_0D[0x03];
    int field_10;
    int field_14;
    int field_18;
    int field_1C;
} State;

extern Entry game_progress[];

void party_panel_init_member_record(State *state, s8 index, float value) {
    Entry *entry;

    state->value_00 = value;
    state->index_05 = index;
    entry = &game_progress[index];
    state->entry_08 = entry;
    state->field_0C = entry->field_0B;
    state->field_10 = entry->field_18;
    state->field_14 = entry->field_1A;
    state->field_18 = entry->field_0D;
    state->field_1C = entry->field_0E;
}
