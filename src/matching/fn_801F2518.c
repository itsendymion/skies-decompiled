typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct InventoryQuerySpecialArtsEntry {
    char name_00[0x11];
    s8 category_11;
    s16 value_12;
    u8 flags_14;
    s8 level_15;
    u8 cost_16;
    s8 member_17;
    u8 pad_18[0x18];
} InventoryQuerySpecialArtsEntry;

typedef struct InventoryQuerySpecialArtsResult {
    u8 enabled_00;
    s8 kind_01;
    u8 pad_02[2];
    u16 cost_04;
    s16 selector_06;
    s16 level_08;
    s16 value_0A;
    const char *name_0C;
    u32 metadata_10;
} InventoryQuerySpecialArtsResult;

typedef struct InventoryQuerySpecialArtsRecord {
    u8 pad_00[0x16];
    s16 rank_16;
    u8 pad_18[0x14];
    s8 learned_2C[8];
    u8 pad_34[0x28];
} InventoryQuerySpecialArtsRecord;

typedef struct InventoryQuerySpecialArtsTable {
    u8 pad_000[0xAF8];
    s8 pairs_AF8[0x3E][2];
} InventoryQuerySpecialArtsTable;

typedef struct InventoryQuerySpecialArtsMenu {
    s32 member_00;
    s32 category_04;
    u8 pad_08[2];
    u8 active_0A;
    s8 best_gap_0B;
    s32 best_0C;
    InventoryQuerySpecialArtsResult results_10[6];
} InventoryQuerySpecialArtsMenu;

extern u8 game_progress[];
extern const InventoryQuerySpecialArtsEntry magic_records[];
extern u32 magic_descriptions[];
extern InventoryQuerySpecialArtsTable *growth_tables;
extern const char special_art_unlearned_name[8];

extern void game_qsort(void *base, u32 count, u32 size, s32 (*compare)(const void *, const void *));
extern s32 inventory_query_compare_priority(const void *a, const void *b);
extern s8 inventory_owned_count(s32 id);

static inline s32 fn_801F2518_owns(s8 *learned, s8 index)
{
    s32 mask = 1;

    if ((learned[index / 8] & (mask << (index % 8))) != 0) {
        return 1;
    }
    return 0;
}

void inventory_query_special_arts(InventoryQuerySpecialArtsMenu *menu)
{
    InventoryQuerySpecialArtsRecord *record;
    s32 member;
    s32 first;
    s32 last;
    s32 i;
    s32 k;
    s32 count;
    s32 gap;
    const InventoryQuerySpecialArtsEntry *entry;
    s8 have;

    menu->active_0A = 1;
    menu->best_0C = -1;
    member = menu->member_00;
    record = (InventoryQuerySpecialArtsRecord *)(game_progress + member * 0x5C);
    for (k = 0; k < 6; k++) {
        menu->results_10[k].selector_06 = -1;
        menu->results_10[k].enabled_00 = 0;
        menu->results_10[k].value_0A = 10000;
        menu->results_10[k].name_0C = 0;
        menu->results_10[k].metadata_10 = 0;
    }

    if (menu->category_04 == 0) {
        first = 0x24;
        last = 0x3B;
    } else {
        if (menu->category_04 != 1) {
            menu->category_04 = -1;
            return;
        }
        if (!fn_801F2518_owns(record->learned_2C, 0x3C) && !fn_801F2518_owns(record->learned_2C, 0x3D)) {
            menu->category_04 = -1;
            return;
        }
        first = 0x3C;
        last = 0x3D;
    }

    count = 0;
    for (i = first; i <= last; i++) {
        entry = &magic_records[i];
        if (entry->member_17 == member) {
            menu->results_10[count].selector_06 = i;
            menu->results_10[count].kind_01 = -2;
            menu->results_10[count].cost_04 = entry->cost_16;
            menu->results_10[count].level_08 = entry->level_15;
            menu->results_10[count].value_0A = growth_tables->pairs_AF8[i][1];
            if (fn_801F2518_owns(record->learned_2C, (s8)i)) {
                menu->results_10[count].enabled_00 = 1;
                menu->results_10[count].name_0C = entry->name_00;
                menu->results_10[count].metadata_10 = magic_descriptions[i];
            } else if (menu->category_04 == 0) {
                menu->results_10[count].enabled_00 = 0;
                menu->results_10[count].name_0C = special_art_unlearned_name;
                menu->results_10[count].metadata_10 = magic_descriptions[i];
            }
            count++;
        }
    }
    game_qsort(menu->results_10, 6, 0x14, inventory_query_compare_priority);

    menu->best_gap_0B = 99;
    for (k = 0; k < 6; k++) {
        if (menu->results_10[k].selector_06 != -1) {
            if (!fn_801F2518_owns(record->learned_2C, (s8)menu->results_10[k].selector_06) && menu->category_04 == 0) {
                gap = menu->results_10[k].value_0A - record->rank_16;
                if (gap < menu->best_gap_0B) {
                    menu->best_0C = k;
                    menu->best_gap_0B = gap;
                }
            }
        }
    }
    if (menu->best_0C != -1) {
        have = inventory_owned_count(0x102);
        if (have - menu->best_gap_0B >= 0) {
            menu->results_10[menu->best_0C].enabled_00 = 1;
        }
    }
}
