typedef unsigned char u8;
typedef unsigned int u32;
typedef struct Inventory {
    short key;
    signed char count;
    u8 reserved;
} Inventory;
typedef struct Row {
    u8 state;
    u8 unknown1[5];
    short id;
    u8 unknown8[4];
    u32 first, second;
} Row;
typedef struct Result {
    int owner, type;
    u8 mode, unknown9, flag, unknownB[5];
    Row rows[6];
} Result;
typedef struct Store {
    u8 unknown[0x354];
    Inventory group1[80], group2[80], group3[80];
    u8 unknown714[0x2F8];
    Inventory group6[40], group7[40];
} Store;
extern Store game_progress;
/* The category is the fourth argument to the row builder. */
extern void inventory_query_equipment_rows(Result *result, Inventory *items, int count, int category);
extern int equipment_check_usable(int owner, short id);
#define DEFINE_AVAILABILITY(name, field, count)                         \
    static inline int name(int owner) {                               \
        int i;                                                        \
        for (i = 0; i < count; i++)                                    \
            if (game_progress.field[i].key != -1 &&                      \
                equipment_check_usable(owner, game_progress.field[i].key) == 2)      \
                return 1;                                             \
        return 0;                                                     \
    }
DEFINE_AVAILABILITY(has_group_1, group1, 80)
DEFINE_AVAILABILITY(has_group_2, group2, 80)
DEFINE_AVAILABILITY(has_group_3, group3, 80)
DEFINE_AVAILABILITY(has_group_6, group6, 40)
DEFINE_AVAILABILITY(has_group_7, group7, 40)
#define BUILD_GROUP(name, field, count)                                \
    if (!name(owner)) {                                               \
        result->type = -1;                                            \
    } else                                                            \
        inventory_query_equipment_rows(result, game_progress.field, count, type)
void inventory_query_equipment(Result *result) {
    int i;
    int type, owner;
    result->flag = 0;
    type = result->type;
    owner = result->owner;
    for (i = 0; i < 6; i++) {
        result->rows[i].id = -1;
        result->rows[i].state = 0;
        result->rows[i].first = 0;
        result->rows[i].second = 0;
    }
    switch (type) {
    case 1:
        BUILD_GROUP(has_group_1, group1, 80);
        break;
    case 2:
        BUILD_GROUP(has_group_2, group2, 80);
        break;
    case 3:
        BUILD_GROUP(has_group_3, group3, 80);
        break;
    case 6:
        BUILD_GROUP(has_group_6, group6, 40);
        break;
    case 7:
        BUILD_GROUP(has_group_7, group7, 40);
        break;
    }
}
