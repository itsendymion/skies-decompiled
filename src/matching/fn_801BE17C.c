typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct DiscoveryChooseDescriptionEntry {
    void *base_00;
    void *unlocked_04;
    void *ranked_08;
    u8 pad_0C[2];
    u8 threshold_0E;
    u8 threshold_0F;
    u8 pad_10[0x18];
} DiscoveryChooseDescriptionEntry;

extern u32 event_flag_bits[];
extern DiscoveryChooseDescriptionEntry discovery_entries[];
extern u8 discovery_price_stage;

static inline s32 fn_801BE17C_flag(u32 bit)
{
    s32 active = event_flag_bits[bit >> 5] & (1 << (bit & 0x1F));
    return (u32)(-active | active) >> 31;
}

static inline s32 fn_801BE17C_rank(s16 id)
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
void *discovery_choose_description(s32 id)
{
    u16 index = (u16)id;
    s8 rank;

    if (fn_801BE17C_flag(index + 0xBAE)) {
        return discovery_entries[index].unlocked_04;
    }
    if (fn_801BE17C_flag(index + 0xC62)) {
        return discovery_entries[index].unlocked_04;
    }
    rank = fn_801BE17C_rank((s16)id);
    switch (rank) {
    case 0:
        return discovery_entries[(u16)id].base_00;
    case 1:
        return discovery_entries[(u16)id].ranked_08;
    case 2:
        return discovery_entries[(u16)id].ranked_08;
    }
    return 0;
}
