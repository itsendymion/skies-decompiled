typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct DiscoveryListBuildSortedItem {
    s8 stage_00;
    s8 pad_01;
    s16 index_02;
    s16 order_04;
} DiscoveryListBuildSortedItem;

typedef struct DiscoveryListBuildSortedEntry {
    u8 pad_00[0x0E];
    u8 low_0E;
    u8 high_0F;
    u8 pad_10[0x14];
    s32 order_24;
} DiscoveryListBuildSortedEntry;

typedef struct DiscoveryListBuildSortedBuffer {
    u8 head_00[8];
    DiscoveryListBuildSortedItem items_08[1];
} DiscoveryListBuildSortedBuffer;

typedef struct DiscoveryListBuildSortedOwner {
    u8 pad_00[0x2C];
    DiscoveryListBuildSortedBuffer *buffer_2C;
} DiscoveryListBuildSortedOwner;

extern DiscoveryListBuildSortedEntry discovery_entries[];
extern u32 event_flag_bits[];
extern u8 discovery_price_stage;

static inline s32 fn_801BD748_flag(u32 bit)
{
    u32 set;

    set = event_flag_bits[bit >> 5] & (1U << (bit & 0x1F));
    set = (u32)(-set | set) >> 31;
    return set;
}

static inline s8 fn_801BD748_stage(s16 index)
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

s32 discovery_list_build_sorted(DiscoveryListBuildSortedOwner *owner, DiscoveryListBuildSortedItem *list, s32 start)
{
    s32 i;
    s32 count;
    s32 a;
    s32 b;
    s16 index;
    s32 stage;
    s16 order;

    for (i = 0; i < 88; i++) {
        list[i].index_02 = -1;
        list[i].stage_00 = -1;
        list[i].pad_01 = 0;
        list[i].order_04 = 0;
    }
    count = i = 0;
    for (; i < 0x58; i++) {
        if (fn_801BD748_flag(0xC62 + i)) {
            continue;
        }
        if (fn_801BD748_flag(0xB54 + i) != 1) {
            continue;
        }
        list[count].index_02 = i;
        list[count].stage_00 = fn_801BD748_stage(i);
        list[count].order_04 = discovery_entries[i].order_24;
        count++;
    }
    for (a = 0; a < count; a++) {
        for (b = a + 1; b < count; b++) {
            if (list[b].order_04 < list[a].order_04) {
                stage = list[b].stage_00;
                index = list[b].index_02;
                order = list[b].order_04;
                list[b].order_04 = list[a].order_04;
                list[b].stage_00 = list[a].stage_00;
                list[b].index_02 = list[a].index_02;
                list[a].order_04 = order;
                list[a].stage_00 = stage;
                list[a].index_02 = index;
            }
        }
    }
    for (i = 0; i < count; i++, start++) {
        owner->buffer_2C->items_08[start].index_02 = list[i].index_02;
        owner->buffer_2C->items_08[start].stage_00 = list[i].stage_00;
        owner->buffer_2C->items_08[start].order_04 = list[i].order_04;
    }
    return start;
}
