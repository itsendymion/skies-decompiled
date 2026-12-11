typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;

typedef struct PartyStoreResetState {
    s8 slots[5];
    u8 count;
    u8 config;
    u8 mode;
    u8 flags;
    s8 metadata[17];
    s16 value1A;
    s16 value1C;
    s16 value1E;
    s16 value20;
    s32 value24;
    s32 value28;
    u8 table0[0x140];
    u8 table1[0x140];
    u8 table2[0x140];
    u8 table3[0x140];
    u8 table4[0x140];
    u8 table7[0x78];
    u8 table5[0xA0];
    u8 table6[0xA0];
} PartyStoreResetState;

extern const s16 character_records[];
extern const s8 weapon_records[];
extern void *memset(void *destination, s32 value, unsigned long size);

void party_store_reset(PartyStoreResetState *state) {
    s32 i;
    const s8 *source;

    memset(state->table0, -1, sizeof(state->table0));
    memset(state->table1, -1, sizeof(state->table1));
    memset(state->table2, -1, sizeof(state->table2));
    memset(state->table3, -1, sizeof(state->table3));
    memset(state->table4, -1, sizeof(state->table4));
    memset(state->table5, -1, sizeof(state->table5));
    memset(state->table6, -1, sizeof(state->table6));
    memset(state->table7, -1, sizeof(state->table7));

    state->slots[0] = -1;
    state->slots[1] = -1;
    state->slots[2] = -1;
    state->slots[3] = -1;
    state->slots[4] = -1;
    state->count = 0;
    state->config = (u8)character_records[0xA1];
    state->mode = 0;
    state->flags = 0;

    source = weapon_records + 0x400;
    for (i = 0; i < 17; i++) {
        state->metadata[i] = *source++;
    }

    state->value1A = 0;
    state->value1C = 0;
    state->value1E = 0;
    state->value20 = 100;
    state->value24 = 0;
    state->value28 = 0;
}
