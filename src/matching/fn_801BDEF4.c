typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct DiscoveryEntryTextEntry {
    u8 pad_00[0x0E];
    u8 low_0E;
    u8 high_0F;
    s32 text_10;
    s32 text_14;
    s32 text_18;
    s32 text_1C;
    s32 text_20;
    u8 pad_24[4];
} DiscoveryEntryTextEntry;

extern DiscoveryEntryTextEntry discovery_entries[];
extern u32 event_flag_bits[];
extern u8 discovery_price_stage;

static inline s32 fn_801BDEF4_flag(u32 bit)
{
    u32 set;

    set = event_flag_bits[bit >> 5] & (1U << (bit & 0x1F));
    set = (u32)(-set | set) >> 31;
    return set;
}

static inline s8 fn_801BDEF4_stage(s16 index)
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

s32 discovery_entry_text(u16 index, u16 kind)
{
    if (kind == 0) {
        if (fn_801BDEF4_flag(0xBAE + index)) {
            return discovery_entries[index].text_10;
        }
        if (fn_801BDEF4_flag(0xC62 + index)) {
            return discovery_entries[index].text_10;
        }
        switch (fn_801BDEF4_stage(index)) {
        case 0:
        case 1:
            return discovery_entries[index].text_14;
        case 2:
            return discovery_entries[index].text_10;
        }
    } else {
        if (fn_801BDEF4_flag(0xBAE + index)) {
            return discovery_entries[index].text_18;
        }
        switch (fn_801BDEF4_stage(index)) {
        case 0:
            return discovery_entries[index].text_20;
        case 1:
            return discovery_entries[index].text_1C;
        case 2:
            return discovery_entries[index].text_1C;
        }
    }
    return 0;
}
