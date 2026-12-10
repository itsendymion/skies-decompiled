typedef signed char s8;
typedef signed short s16;

typedef struct Fn80068778Inner {
    unsigned char pad_00[0x3C];
    int timer;
    unsigned char pad_40[4];
    s16 first_value;
    s16 second_value;
    s16 third_value;
} Fn80068778Inner;

typedef struct Fn80068778Outer {
    unsigned char pad_00[0x24];
    Fn80068778Inner *inner;
} Fn80068778Outer;

typedef struct Fn80068778Record {
    unsigned char pad_00[0xE];
    s16 flags;
} Fn80068778Record;

extern Fn80068778Outer *battle_piece_tasks[];
extern Fn80068778Record *battle_members[];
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
