typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct DiscoveryItemFillRankEntry {
    u8 pad_00[0x0E];
    u8 threshold_0E;
    u8 threshold_0F;
    u32 cost_10;
    u32 cost_14;
    u8 pad_18[0x10];
} DiscoveryItemFillRankEntry;

typedef struct DiscoveryItemFillRankItem {
    s8 rank_00;
    u8 available_01;
    s16 id_02;
} DiscoveryItemFillRankItem;

extern u32 event_flag_bits[];
extern DiscoveryItemFillRankEntry discovery_entries[];
extern u8 discovery_price_stage;
extern u8 game_progress[];

static inline s32 fn_801BE2F0_flag(u32 bit)
{
    s32 active = event_flag_bits[bit >> 5] & (1 << (bit & 0x1F));
    return (u32)(-active | active) >> 31;
}

static inline s32 fn_801BE2F0_rank(s16 id)
{
    u8 level = discovery_price_stage;
    s8 result;

    if (id == -1) {
        return -1;
    }
    if (level >= 0x18) {
        return -1;
    }
    result = 0;
    if (level >= discovery_entries[id].threshold_0E) {
        result = 2;
    } else if (level >= discovery_entries[id].threshold_0F) {
        result = 1;
    }
    return result;
}

void discovery_item_fill_rank(DiscoveryItemFillRankItem *item, u8 mode)
{
    s8 rank;
    u32 required;

    rank = fn_801BE2F0_rank(item->id_02);
    item->rank_00 = rank;
    if (mode == 0) {
        switch (rank) {
        case 0:
            item->available_01 = 1;
            return;
        case 1:
            required = discovery_entries[item->id_02].cost_14;
            goto check;
        case 2:
            required = discovery_entries[item->id_02].cost_10;
        check:
            if (fn_801BE2F0_flag(item->id_02 + 0xC08) || fn_801BE2F0_flag(item->id_02 + 0xC62)) {
                item->available_01 = 1;
                return;
            }
            if (*(u32 *)(game_progress + 0x34C) >= required) {
                item->available_01 = 0;
                return;
            }
            item->available_01 = 1;
            return;
        }
    } else {
        item->available_01 = 0;
    }
}
