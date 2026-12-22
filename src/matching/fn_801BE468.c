typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct DiscoveryFlagsRefreshEntry {
    u8 pad_00[0x0C];
    u16 required_0C;
    u8 threshold_0E;
    u8 threshold_0F;
    u8 pad_10[0x18];
} DiscoveryFlagsRefreshEntry;

extern u32 event_flag_bits[];
extern DiscoveryFlagsRefreshEntry discovery_entries[];
extern u8 discovery_price_stage;

static inline s32 fn_801BE468_flag(u32 bit)
{
    u32 mask = 1 << (bit & 0x1F);
    s32 active = mask & event_flag_bits[bit >> 5];
    return (u32)(-active | active) >> 31;
}

static inline void fn_801BE468_set(u32 bit)
{
    event_flag_bits[bit >> 5] |= 1 << (bit & 0x1F);
}

static inline void fn_801BE468_clear(u32 bit)
{
    event_flag_bits[bit >> 5] &= ~(1 << (bit & 0x1F));
}

static inline s32 fn_801BE468_rank(s16 id, u8 level)
{
    s8 rank;
    DiscoveryFlagsRefreshEntry *entry;

    if (id == -1) {
        return -1;
    }
    if (level >= 0x18) {
        return -1;
    }
    entry = &discovery_entries[id];
    rank = 0;
    if (level >= entry->threshold_0E) {
        rank = 2;
    } else if (level >= entry->threshold_0F) {
        rank = 1;
    }
    return rank;
}

static inline void fn_801BE468_release(u8 level)
{
    s32 i;
    s8 rank;
    u32 bit;

    for (i = 0; i < 0x58; i++) {
        rank = fn_801BE468_rank((s16)i, level);
        if (rank == 2) {
            bit = i + 0x8A2;
            if (fn_801BE468_flag(bit)) {
                fn_801BE468_clear(i + 0xC08);
                fn_801BE468_clear(bit);
            }
        }
    }
}

void discovery_flags_refresh(void)
{
    u8 level = discovery_price_stage;
    s32 i;
    u16 required;

    fn_801BE468_release(level);
    if (event_flag_bits[0x20] & 0x00400000) {
        return;
    }
    for (i = 0; i < 0x58; i++) {
        required = discovery_entries[i].required_0C;
        if (!fn_801BE468_flag(i + 0xC62)) {
            if (level >= required) {
                fn_801BE468_set(i + 0xBAE);
            } else {
                fn_801BE468_clear(i + 0xBAE);
            }
        }
    }
}
