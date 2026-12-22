typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;

typedef struct DiscoveryRankForLevelRow {
    char pad_00[0x0E];
    u8 upper_0E;
    u8 lower_0F;
    char pad_10[0x18];
} DiscoveryRankForLevelRow;

extern u8 discovery_price_stage;
extern DiscoveryRankForLevelRow discovery_entries[];

static inline s32 row_level_rank(s16 index)
{
    u8 level = discovery_price_stage;
    s8 result;

    if (index == -1) {
        return -1;
    }
    if (level >= 0x18) {
        return -1;
    }
    result = 0;
    if (level >= discovery_entries[index].upper_0E) {
        result = 2;
    } else if (level >= discovery_entries[index].lower_0F) {
        result = 1;
    }
    return result;
}

s32 discovery_rank_for_level(s16 index)
{
    return row_level_rank(index);
}
