typedef signed char s8;
typedef signed short s16;
typedef signed int s32;

typedef struct State80069D34 {
    unsigned char pad_00[0x3C];
    s32 delta;
    unsigned char pad_40[4];
    s16 value;
} State80069D34;

typedef struct Object80069D34 {
    unsigned char pad_00[0x24];
    State80069D34 *state;
} Object80069D34;

typedef struct Source80069D34 {
    unsigned char pad_00[6];
    s16 first;
    s16 second;
} Source80069D34;

typedef struct Flag20_80069D34 {
    unsigned char pad_00[8];
    s8 active;
    unsigned char pad_09[0x17];
} Flag20_80069D34;

typedef struct Flag10_80069D34 {
    unsigned char pad_00[8];
    s8 active;
    unsigned char pad_09[7];
} Flag10_80069D34;

extern Object80069D34 *battle_piece_tasks[];
extern Flag20_80069D34 battle_command_records[];
extern Flag10_80069D34 battle_slots[];
extern Source80069D34 *party_spirit;

void battle_action_restore_all_spirit(int unused0, s16 index, int unused2, s8 value) {
    State80069D34 *state = battle_piece_tasks[index]->state;

    state->delta = party_spirit->first - party_spirit->second;
    battle_piece_tasks[index]->state->value = value;
    battle_command_records[index].active = 1;
    battle_slots[index].active = 1;
    (void)unused0;
    (void)unused2;
}
