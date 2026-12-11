typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct InventoryQueryArtsEntry {
    u8 pad_00[0x11];
    s8 category_11;
    s16 value_12;
    u8 flags_14;
    s8 level_15;
    u8 cost_16;
    u8 pad_17[0x19];
} InventoryQueryArtsEntry;

typedef struct InventoryQueryArtsResult {
    u8 enabled_00;
    s8 kind_01;
    u8 pad_02[2];
    u16 cost_04;
    s16 selector_06;
    s16 level_08;
    s16 value_0A;
    const InventoryQueryArtsEntry *entry_0C;
    u32 metadata_10;
} InventoryQueryArtsResult;

typedef struct InventoryQueryArtsMenu {
    s32 member_00;
    s32 category_04;
    u8 pad_08;
    u8 active_09;
    u8 count_0A;
    u8 pad_0B[5];
    InventoryQueryArtsResult results_10[6];
} InventoryQueryArtsMenu;

extern u8 game_progress[];
extern const InventoryQueryArtsEntry magic_records[];
extern u32 magic_descriptions[];

extern void game_qsort(void *base, u32 count, u32 size, s32 (*compare)(const void *, const void *));
extern s32 inventory_query_compare_priority(const void *a, const void *b);

static inline s32 fn_801F224C_owns(u8 *record, s8 index)
{
    s32 mask = 1;

    if (((s8)record[(index / 8) + 0x2C] & (mask << (index % 8))) != 0) {
        return 1;
    }
    return 0;
}

static inline s32 fn_801F224C_has_category(u8 *record, s32 category)
{
    s32 i;

    for (i = 0; i < 36; i++) {
        if (fn_801F224C_owns(record, (s8)i) && category == magic_records[i].category_11) {
            return 1;
        }
    }
    return 0;
}

void inventory_query_arts(InventoryQueryArtsMenu *menu)
{
    s32 kind;
    s32 category;
    s32 found;
    s32 index;
    s32 k;
    s32 count;
    u8 *record;
    InventoryQueryArtsResult *result;

    menu->count_0A = 0;
    category = menu->category_04;
    record = game_progress + menu->member_00 * 0x5C;
    for (k = 0; k < 6; k++) {
        menu->results_10[k].selector_06 = -1;
        menu->results_10[k].value_0A = 10000;
        menu->results_10[k].enabled_00 = 0;
        menu->results_10[k].entry_0C = 0;
        menu->results_10[k].metadata_10 = 0;
    }

    found = fn_801F224C_has_category(record, category);

    if (!found) {
        menu->category_04 = -1;
        menu->active_09 = 0;
    } else {
        for (index = count = 0; index < 36; index++) {
            if (fn_801F224C_owns(record, (s8)index)) {
                kind = magic_records[index].category_11;
                if (kind == category) {
                    result = &menu->results_10[count];
                    count++;
                    if ((magic_records[index].flags_14 & 4) && (s8)record[0xD] > 0) {
                        result->enabled_00 = 1;
                    } else {
                        result->enabled_00 = 0;
                    }
                    result->selector_06 = index;
                    result->kind_01 = -2;
                    result->cost_04 = magic_records[index].cost_16;
                    result->level_08 = magic_records[index].level_15;
                    result->entry_0C = &magic_records[index];
                    result->value_0A = magic_records[index].value_12;
                    result->metadata_10 = magic_descriptions[index];
                }
            }
        }
        game_qsort(menu->results_10, 6, 0x14, inventory_query_compare_priority);
    }
}
