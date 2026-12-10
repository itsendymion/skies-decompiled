/* Initializes the shared entry table from the current settings. */
typedef unsigned char u8;
typedef signed char s8;

typedef struct State {
    char pad_00[0x35];
    u8 count_35;
    char pad_36[6];
    s8 value_3C;
    char pad_3D[0x23];
    s8 value_60;
    char pad_61[0x23];
    s8 value_84;
    char pad_85[0x23];
    s8 value_A8;
} State;

typedef struct Root {
    char pad_00[0x24];
    State *state_24;
} Root;

typedef struct Settings {
    char pad_00[0x2D4];
    u8 count_2D4;
} Settings;

extern Root *shop_screen_task;
extern Settings party_derived_stats;
extern void shop_copy_party_member(u8 index);
extern void shop_copy_ship(void);

void shop_init_entry_table(void) {
    unsigned int i;

    shop_screen_task->state_24->count_35 = party_derived_stats.count_2D4;
    shop_screen_task->state_24->value_A8 = -1;
    shop_screen_task->state_24->value_84 = -1;
    shop_screen_task->state_24->value_60 = -1;
    shop_screen_task->state_24->value_3C = -1;

    for (i = 0; i < shop_screen_task->state_24->count_35; i++) {
        shop_copy_party_member((u8)i);
    }

    shop_copy_ship();
}
