typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct DiscoveryListBuildSortedStageItem {
    s8 stage_00;
    s8 flag_01;
    s16 index_02;
    s16 order_04;
} DiscoveryListBuildSortedStageItem;

typedef struct DiscoveryListBuildSortedStageEntry {
    u8 pad_00[0x0E];
    u8 low_0E;
    u8 high_0F;
    u8 pad_10[0x14];
    s32 order_24;
} DiscoveryListBuildSortedStageEntry;

typedef struct DiscoveryListBuildSortedStageBuffer {
    u32 level_00;
    s16 rows_04;
    s16 count_06;
    DiscoveryListBuildSortedStageItem items_08[1];
} DiscoveryListBuildSortedStageBuffer;

typedef struct DiscoveryListBuildSortedStageOwner {
    u8 pad_00[0x2C];
    DiscoveryListBuildSortedStageBuffer *buffer_2C;
} DiscoveryListBuildSortedStageOwner;

extern DiscoveryListBuildSortedStageEntry discovery_entries[];
extern u32 event_flag_bits[];
extern u8 discovery_price_stage;
extern u16 shop_number;

extern void *arena_allocate_counted_flagged_list0(s32 heap, s32 size);
extern void arena_free_list0_clone(void *block);
extern void discovery_item_fill_rank(DiscoveryListBuildSortedStageItem *item, u8 mode);

static inline s32 fn_801BDAC8_flag(u32 bit)
{
    u32 set;

    set = event_flag_bits[bit >> 5] & (1U << (bit & 0x1F));
    set = (u32)(-set | set) >> 31;
    return set;
}

static inline s8 fn_801BDAC8_stage(s16 index)
{
    u8 level;
    s32 stage;

    level = discovery_price_stage;
    if (index == -1) {
        return -1;
    }
    if (level >= 0x18) {
        return -1;
    }
    stage = 0;
    if (level >= discovery_entries[index].low_0E) {
        stage = 2;
    } else if (level >= discovery_entries[index].high_0F) {
        stage = 1;
    }
    return stage;
}

void discovery_list_build_sorted_stage(DiscoveryListBuildSortedStageOwner *owner)
{
    s32 a;
    s32 i;
    s32 count;
    s32 total;
    DiscoveryListBuildSortedStageItem *list;
    s32 b;
    s16 index;
    s16 order;

    list = arena_allocate_counted_flagged_list0(1, 0x21C);
    for (i = 0; i < 90; i++) {
        list[i].index_02 = owner->buffer_2C->items_08[i].index_02 = -1;
        list[i].stage_00 = owner->buffer_2C->items_08[i].stage_00 = -1;
        list[i].flag_01 = owner->buffer_2C->items_08[i].flag_01 = 0;
        list[i].order_04 = owner->buffer_2C->items_08[i].order_04 = 0;
    }
    owner->buffer_2C->level_00 = shop_number;
    total = 0;
    count = 0;
    owner->buffer_2C->count_06 = owner->buffer_2C->rows_04 = i = 0;
    for (; i < 0x58; i++) {
        if ((fn_801BDAC8_stage(i) == 0 && fn_801BDAC8_flag(0xC62 + i)) || fn_801BDAC8_stage(i) == 2 ||
            fn_801BDAC8_stage(i) == 1) {
            list[count].index_02 = i;
            list[count].order_04 = discovery_entries[i].order_24;
            count++;
        }
    }
    for (a = 0; a < count; a++) {
        for (b = a + 1; b < count; b++) {
            if (list[b].order_04 < list[a].order_04) {
                index = list[b].index_02;
                order = list[b].order_04;
                list[b].order_04 = list[a].order_04;
                list[b].index_02 = list[a].index_02;
                list[a].order_04 = order;
                list[a].index_02 = index;
            }
        }
    }
    for (i = 0; i < count; i++, total++) {
        owner->buffer_2C->items_08[total].index_02 = list[i].index_02;
        owner->buffer_2C->items_08[total].order_04 = list[i].order_04;
        discovery_item_fill_rank(&owner->buffer_2C->items_08[total], 0);
    }
    owner->buffer_2C->items_08[total].flag_01 = -1;
    owner->buffer_2C->items_08[total].index_02 = -1;
    owner->buffer_2C->items_08[total].stage_00 = -1;
    owner->buffer_2C->count_06 = total;
    owner->buffer_2C->rows_04 = total / 6 + ((total % 6) != 0);
    arena_free_list0_clone(list);
}
