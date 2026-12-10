typedef signed char s8;
typedef signed short s16;
typedef signed int s32;

typedef struct Middle8006ADAC {
    unsigned char pad_00[0x3C];
    s32 delta;
    unsigned char pad_40[4];
    s16 value;
} Middle8006ADAC;

typedef struct Entity8006ADAC {
    unsigned char pad_00[0x24];
    Middle8006ADAC *middle;
} Entity8006ADAC;

typedef struct Data8006ADAC {
    unsigned char pad_00[0x14];
    s32 first;
    s32 second;
} Data8006ADAC;

typedef struct Flag20_8006ADAC {
    unsigned char pad_00[8];
    s8 active;
    unsigned char pad_09[0x17];
} Flag20_8006ADAC;

typedef struct Flag10_8006ADAC {
    unsigned char pad_00[8];
    s8 active;
    unsigned char pad_09[7];
} Flag10_8006ADAC;

extern Entity8006ADAC *battle_piece_tasks[];
extern Data8006ADAC *battle_members[];
extern Flag20_8006ADAC battle_command_records[];
extern Flag10_8006ADAC battle_slots[];

void battle_action_restore_all_hp_twin(int unused0, s16 index, int unused2, s8 value)
{
    s32 delta = battle_members[index]->second - battle_members[index]->first;

    battle_command_records[index].active = 1;
    battle_slots[index].active = 1;
    battle_piece_tasks[index]->middle->delta = delta;
    battle_piece_tasks[index]->middle->value = value;
    (void)unused0;
    (void)unused2;
}
