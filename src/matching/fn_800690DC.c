typedef signed char s8;
typedef signed short s16;
typedef signed int s32;

typedef struct Middle800690DC {
    unsigned char pad_00[0x3C];
    s32 delta0;
    s32 delta1;
    s16 value;
} Middle800690DC;

typedef struct Entity800690DC {
    unsigned char pad_00[0x24];
    Middle800690DC *middle;
} Entity800690DC;

typedef struct Data800690DC {
    unsigned char pad_00[0x14];
    s32 first;
    s32 second;
    unsigned char pad_1C[0xE2];
    s8 byte0;
    s8 byte1;
} Data800690DC;

extern Entity800690DC *battle_piece_tasks[];
extern Data800690DC *battle_members[];

void battle_action_full_restore_amounts(int unused0, s16 index, int unused2, s8 value)
{
    battle_piece_tasks[index]->middle->delta0 =
        (s16)(battle_members[index]->second - battle_members[index]->first);
    battle_piece_tasks[index]->middle->delta1 =
        (s16)(battle_members[index]->byte1 - battle_members[index]->byte0);
    battle_piece_tasks[index]->middle->value = value;
    (void)unused0;
    (void)unused2;
}
