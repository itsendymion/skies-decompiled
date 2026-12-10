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
/* Group 4 spans the adjacent 30-, 40-, and 40-entry inventory lists. */
typedef struct Store {
    u8 unknown[0x354];
    Inventory group1[80], group2[80], group3[80], group0[80], group5[80], group4[110];
} Store;
extern Store game_progress;
/* The category is the fourth argument, retained in r6 through each scan. */
extern void inventory_query_item_rows(Result *result, Inventory *items, int count, int category);
#define DEFINE_AVAILABILITY(name, field, count)                                        \
    static inline int name(void) {                                                     \
        int i;                                                                         \
        for (i = 0; i < count; i++)                                                    \
            if (game_progress.field[i].key != -1)                                       \
                return 1;                                                              \
        return 0;                                                                      \
    }
DEFINE_AVAILABILITY(has_group_0, group0, 80)
DEFINE_AVAILABILITY(has_group_1, group1, 80)
DEFINE_AVAILABILITY(has_group_2, group2, 80)
DEFINE_AVAILABILITY(has_group_3, group3, 80)
DEFINE_AVAILABILITY(has_group_4, group4, 110)
DEFINE_AVAILABILITY(has_group_5, group5, 80)
#define BUILD_GROUP(name, field, count)                                                \
    if (!name()) {                                                                     \
        result->type = -1;                                                             \
    } else                                                                             \
        inventory_query_item_rows(result, game_progress.field, count, type)
void inventory_query_items(Result *result) {
    int i;
    int type;
    result->flag = 0;
    type = result->type;
    for (i = 0; i < 6; i++) {
        result->rows[i].id = -1;
        result->rows[i].state = 0;
        result->rows[i].first = 0;
        result->rows[i].second = 0;
    }
    switch (type) {
    case 0:
        BUILD_GROUP(has_group_0, group0, 80);
        break;
    case 1:
        BUILD_GROUP(has_group_1, group1, 80);
        break;
    case 2:
        BUILD_GROUP(has_group_2, group2, 80);
        break;
    case 3:
        BUILD_GROUP(has_group_3, group3, 80);
        break;
    case 4:
        BUILD_GROUP(has_group_4, group4, 110);
        break;
    case 5:
        BUILD_GROUP(has_group_5, group5, 80);
        break;
    }
}
