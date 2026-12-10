typedef signed char s8;
typedef signed short s16;
typedef signed int s32;

typedef struct State80069AE4 {
    unsigned char pad_00[0x3C];
    s32 delta;
    unsigned char pad_40[4];
    s16 value;
} State80069AE4;

typedef struct Object80069AE4 {
    unsigned char pad_00[0x24];
    State80069AE4 *state;
} Object80069AE4;

typedef struct Source80069AE4 {
    unsigned char pad_00[0x14];
    s32 first;
    s32 second;
} Source80069AE4;

typedef struct Flag20_80069AE4 {
    unsigned char pad_00[8];
    s8 active;
    unsigned char pad_09[0x17];
} Flag20_80069AE4;

typedef struct Flag10_80069AE4 {
    unsigned char pad_00[8];
    s8 active;
    unsigned char pad_09[7];
} Flag10_80069AE4;

extern Object80069AE4 *battle_piece_tasks[];
extern Flag20_80069AE4 battle_command_records[];
extern Flag10_80069AE4 battle_slots[];
extern Source80069AE4 *battle_members[];

void battle_action_restore_all_hp(int unused0, s16 index, int unused2, s8 value)
{
    battle_piece_tasks[index]->state->delta =
        battle_members[index]->second - battle_members[index]->first;
    battle_piece_tasks[index]->state->value = value;
    battle_command_records[index].active = 1;
    battle_slots[index].active = 1;
    (void)unused0;
    (void)unused2;
}
