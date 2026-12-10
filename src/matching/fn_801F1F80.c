typedef unsigned char u8;
typedef signed char s8;
typedef signed short s16;
typedef unsigned int u32;

typedef struct Store {
    u8 pad_000[0x328];
    s8 members_328[4];
    u8 pad_32C[0x1568 - 0x32C];
    s8 current_1568;
} Store;

/* Item table row: 0x24 bytes (.rodata), indexed from item id 0xF0. */
typedef struct ItemRow {
    u8 pad_00[0x11];
    u8 flags_11;
    s8 kind_12;
    u8 cost_13;
    u8 pad_14[0x10];
} ItemRow;

/* Spell table row: 0x24 bytes, indexed from id 0x1E0. */
typedef struct SpellRow {
    u8 pad_00[0x11];
    u8 flags_11;
    u8 value_12;
    u8 pad_13[0x11];
} SpellRow;

/* Equipment table row: 0x20 bytes. */
typedef struct GearRow {
    u8 pad_00[0x11];
    s8 extra_11;
    u8 pad_12[0x0E];
} GearRow;

/* One inventory entry: id and count. */
typedef struct Holding {
    s16 id_00;
    u8 count_02;
    u8 pad_03;
} Holding;

/* One listed entry: 0x14 bytes. */
typedef struct ListSlot {
    u8 marked_00;
    u8 count_01;
    s8 extra_02;
    u8 pad_03;
    s16 cost_04;
    s16 id_06;
    s16 kind_08;
    u8 pad_0A[2];
    void *data_0C;
    u32 value_10;
} ListSlot;

typedef struct ItemList {
    u8 pad_00[8];
    s8 page_08;
    u8 page_count_09;
    u8 pad_0A[6];
    ListSlot slots_10[6];
} ItemList;

extern Store game_progress;
extern s8 script_byte_variables[];
extern const ItemRow item_records[];
extern SpellRow ship_item_records[];
extern GearRow weapon_records[];
extern u32 item_descriptions[];
extern int item_category(s16 id);
extern void *item_data_row(s16 id);
extern u32 item_description_text(int id);

static inline void mark_member(ListSlot *slot) {
    int j;
    for (j = 0; j < 4; j++) {
        if (game_progress.members_328[j] == 2) {
            slot->marked_00 = 1;
            return;
        }
    }
}

void inventory_query_item_rows(ItemList *list, Holding *items, int count, int category) {
    s16 id;
    int i;
    int seen;
    int accepted;

    accepted = 0;
    seen = 0;
    i = 0;
    while (i < count) {
        id = items->id_00;
        if (id != -1) {
            if (list->page_08 * 6 <= seen && accepted < 6) {
                list->slots_10[accepted].id_06 = id;
                list->slots_10[accepted].marked_00 = 0;
                list->slots_10[accepted].count_01 = items->count_02;
                switch (category) {
                case 0: {
                    s16 index = id - 240;
                    /* the slot's generic data pointer is non-const, like item_data_row's result */
                    ItemRow *entry = (ItemRow *)&item_records[index];
                    list->slots_10[accepted].data_0C = entry;
                    list->slots_10[accepted].value_10 = item_descriptions[index];
                    list->slots_10[accepted].extra_02 = -1;
                    list->slots_10[accepted].cost_04 = item_records[index].cost_13;
                    list->slots_10[accepted].kind_08 = item_records[index].kind_12;
                    if (item_records[index].flags_11 & 4) {
                        switch (entry->kind_12) {
                        case 53: case 75: case 76:
                            mark_member(&list->slots_10[accepted]);
                            break;
                        default:
                            list->slots_10[accepted].marked_00 = 1;
                            break;
                        }
                    }
                    break;
                }
                case 4: {
                    int kind = item_category(id);
                    list->slots_10[accepted].data_0C = item_data_row(id);
                    list->slots_10[accepted].value_10 = item_description_text(id);
                    list->slots_10[accepted].cost_04 = 240;
                    if (kind == 7) {
                        s16 index = id - 480;
                        SpellRow *entry = &ship_item_records[index];
                        u8 flags = entry->flags_11;
                        list->slots_10[accepted].kind_08 = entry->value_12;
                        if ((flags & 4) && game_progress.current_1568 != -1) {
                            s8 area = script_byte_variables[6];
                            if ((area < 0 || area > 4) && area != 12)
                                list->slots_10[accepted].marked_00 = 1;
                        }
                    }
                    break;
                }
                case 1:
                    list->slots_10[accepted].extra_02 = weapon_records[id].extra_11;
                case 5:
                default:
                    list->slots_10[accepted].data_0C = item_data_row(id);
                    list->slots_10[accepted].value_10 = item_description_text(id);
                    break;
                }
                accepted++;
            }
            seen++;
        }
        items++;
        i++;
    }
    {
        int pages = seen / 6;
        if (seen % 6) pages++;
        list->page_count_09 = pages;
    }
}
