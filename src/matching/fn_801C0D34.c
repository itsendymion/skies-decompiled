typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct InventorySpareCountPart {
    s16 id_00;
    u8 pad_02[8];
} InventorySpareCountPart;

typedef struct InventorySpareCountTable {
    u8 pad_00[0xD8];
    InventorySpareCountPart parts_D8[4];
    u8 pad_100[0x0A];
    s16 ships_10A[3];
} InventorySpareCountTable;

typedef struct InventorySpareCountOwner {
    u8 pad_00[0x24];
    InventorySpareCountTable *table_24;
} InventorySpareCountOwner;

extern u8 party_derived_stats[];
extern s8 game_progress[];
extern InventorySpareCountOwner *shop_screen_task;

extern s8 inventory_owned_count(s32 id);
extern s32 item_category(s32 id);

static inline s32 equipped_count(s32 id, s32 offset)
{
    s32 count = 0;
    u32 i;
    s8 *slot;
    s8 *member;

    slot = game_progress;
    for (i = 0; i < (s8)party_derived_stats[0x2D4]; slot++, i++) {
        member = game_progress + slot[0x328] * 0x5C;
        if ((s16)id == *(s16 *)(member + offset)) {
            count++;
        }
    }
    return count;
}

u8 inventory_spare_count(s32 id)
{
    u32 count;
    u32 i;

    if ((s16)id == -1) {
        return 0;
    }
    count = inventory_owned_count(id);
    switch (item_category(id)) {
    case 0:
        count -= equipped_count(id, 0x10);
        break;
    case 1:
        count -= equipped_count(id, 0x12);
        break;
    case 2:
        count -= equipped_count(id, 0x14);
        break;
    case 5:
        if (count != 0) {
            for (i = 0; i < 4; i++) {
                if (count == 0) {
                    break;
                }
                if (shop_screen_task->table_24->parts_D8[i].id_00 == (s16)id) {
                    count--;
                }
            }
        }
        break;
    case 6:
        for (i = 0; i < 3; i++) {
            if (count == 0) {
                break;
            }
            if (shop_screen_task->table_24->ships_10A[i] == (s16)id) {
                count--;
            }
        }
        break;
    }
    return count;
}
