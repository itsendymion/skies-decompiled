typedef signed char s8;
typedef signed short s16;

typedef struct BattleActionTimedResult500Inner {
    unsigned char pad_00[0x3C];
    int timer;
    unsigned char pad_40[4];
    s16 first_value;
    s16 second_value;
    s16 third_value;
} BattleActionTimedResult500Inner;

typedef struct BattleActionTimedResult500Outer {
    unsigned char pad_00[0x24];
    BattleActionTimedResult500Inner *inner;
} BattleActionTimedResult500Outer;

typedef struct BattleActionTimedResult500Record {
    unsigned char pad_00[0xE];
    s16 flags;
} BattleActionTimedResult500Record;

extern BattleActionTimedResult500Outer *battle_piece_tasks[];
extern BattleActionTimedResult500Record *battle_members[];
extern unsigned char battle_command_records[];
extern unsigned char battle_slots[];

void battle_action_timed_result_500(int unused0, int raw_index, int unused2, s8 unused3)
{
    s16 index = raw_index;
    int disabled = (battle_members[index]->flags >> 3) & 1;

    if (disabled) {
        return;
    }

    battle_piece_tasks[index]->inner->timer = 500;
    battle_piece_tasks[index]->inner->first_value = 33;
    battle_piece_tasks[index]->inner->second_value = 21;
    battle_piece_tasks[index]->inner->third_value = 20;
    battle_command_records[index * 0x20 + 8] = 1;
    battle_slots[index * 0x10 + 8] = 1;

    (void)unused0;
    (void)unused2;
    (void)unused3;
}
