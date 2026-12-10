typedef signed char s8;
typedef signed short s16;
typedef signed int s32;

typedef struct Middle800691D8 {
    unsigned char pad_00[0x3C];
    s32 delta;
    unsigned char pad_40[4];
    s16 value;
} Middle800691D8;

typedef struct Entity800691D8 {
    unsigned char pad_00[0x24];
    Middle800691D8 *middle;
} Entity800691D8;

typedef struct Data800691D8 {
    unsigned char pad_00[0xFE];
    s8 first;
    s8 second;
} Data800691D8;

extern Entity800691D8 *battle_piece_tasks[];
extern Data800691D8 *battle_members[];

void battle_action_byte_gap_amount(int unused0, s16 index, int unused2, s8 value)
{
    battle_piece_tasks[index]->middle->delta =
        (s16)(battle_members[index]->second - battle_members[index]->first);
    battle_piece_tasks[index]->middle->value = value;
    (void)unused0;
    (void)unused2;
}
