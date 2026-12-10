typedef unsigned char u8;
typedef signed short s16;
typedef unsigned int u32;

typedef struct SourceEntry {
    s16 value_00;
    s16 value_02;
    u8 value_04;
    u8 value_05;
} SourceEntry;

typedef struct SettingsTable {
    u8 pad_00[4];
    s16 value_04;
    s16 value_06;
    s16 value_08;
    u8 pad_0A[0x10];
    s16 value_1A;
    s16 value_1C;
    u8 pad_1E[6];
    SourceEntry entries[5];
} SettingsTable;

typedef struct InputState {
    u8 value_00;
    u8 pad_01;
    u8 value_02;
    u8 pad_03[0x11];
    u32 value_14;
    s16 first_18[5];
    s16 second_22[3];
} InputState;

typedef struct DestinationEntry {
    s16 value_00;
    s16 value_02;
    s16 value_04;
    s16 value_06;
    u8 value_08;
    u8 value_09;
} DestinationEntry;

typedef struct DestinationState {
    u8 pad_00[0xC8];
    u8 *value_C8;
    u8 value_CC;
    u8 pad_CD;
    s16 value_CE;
    s16 value_D0;
    u8 pad_D2[2];
    u32 value_D4;
    DestinationEntry entries_D8[5];
    s16 value_10A;
    s16 value_10C;
    s16 value_10E;
    u8 pad_110[2];
    s16 value_112;
    s16 value_114;
    s16 value_116;
} DestinationState;

typedef struct Root {
    u8 pad_00[0x24];
    DestinationState *state_24;
} Root;

extern Root *shop_screen_task;
extern u8 party_derived_stats[];
extern u8 game_progress[];

void shop_copy_ship(void)
{
    InputState *input = (InputState *)(game_progress + 0x1568);
    SettingsTable *settings = (SettingsTable *)(party_derived_stats + 0x2DC);
    int i;

    shop_screen_task->state_24->value_CC = input->value_00;
    shop_screen_task->state_24->value_C8 = &input->value_02;
    shop_screen_task->state_24->value_D4 = input->value_14;

    for (i = 0; i < 5; i++) {
        shop_screen_task->state_24->entries_D8[i].value_00 = input->first_18[i];
        shop_screen_task->state_24->entries_D8[i].value_02 = 0;
        shop_screen_task->state_24->entries_D8[i].value_04 = settings->entries[i].value_00;
        shop_screen_task->state_24->entries_D8[i].value_06 = settings->entries[i].value_02;
        shop_screen_task->state_24->entries_D8[i].value_08 = settings->entries[i].value_04;
        shop_screen_task->state_24->entries_D8[i].value_09 = settings->entries[i].value_05;
    }

    shop_screen_task->state_24->value_10A = input->second_22[0];
    shop_screen_task->state_24->value_10C = input->second_22[1];
    shop_screen_task->state_24->value_10E = input->second_22[2];
    shop_screen_task->state_24->value_CE = settings->value_04;
    shop_screen_task->state_24->value_D0 = settings->value_06;
    shop_screen_task->state_24->value_112 = settings->value_1A;
    shop_screen_task->state_24->value_114 = settings->value_08;
    shop_screen_task->state_24->value_116 = settings->value_1C;
}
