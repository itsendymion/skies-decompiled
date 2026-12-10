typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Fn801946E8Event {
    u32 pad_00;
    u32 flag_04;
    u32 pad_08;
} Fn801946E8Event;

typedef struct Fn801946E8GridEntry {
    s32 field_00[9];
    s32 key_24;
} Fn801946E8GridEntry;

typedef struct Fn801946E8Config {
    u8 pad_000[0x70C];
    s32 mode_70C;
} Fn801946E8Config;

extern Fn801946E8Event panel_labels[];
extern Fn801946E8Config menu_page_records;
extern Fn801946E8GridEntry discovery_entries[];
extern u32 event_flag_bits[];

/* Bit test on the global flag words; the argument is evaluated once per use. */
#define FN801946E8_FLAG(n) (event_flag_bits[(u32)(n) >> 5] & (1 << ((u32)(n) & 0x1F)))

/* Index of the grid entry keyed `target`, 0 when absent. Retail has no return
 * on the (unreachable) path where the scan ends early without a match. */
static inline s32 fn_801946E8_grid_index(s32 target)
{
    s32 i;

    for (i = 0; i < 0x58; i++) {
        if (target == discovery_entries[i].key_24) {
            return i;
        }
    }
    if (i == 0x58) {
        return 0;
    }
}

/* Returns whether the event `base + value * step` is flagged (mode 0: its own flag
 * id; mode 1: flag 0xB54 + its grid index); other modes return `value`. The
 * switch returns keep retail's explicit 1/0 branches. */
s32 field_menu_list_entry_found(s32 value, s32 base, s32 step)
{
    u32 flag;

    switch (menu_page_records.mode_70C) {
    case 0:
        flag = panel_labels[base + value * step].flag_04;
        switch (FN801946E8_FLAG(flag) != 0) {
        default:
            return 1;
        case 0:
            return 0;
        }
    case 1:
        switch (FN801946E8_FLAG(fn_801946E8_grid_index(base + value * step) + 0xB54)) {
        default:
            return 1;
        case 0:
            return 0;
        }
    }
    return value;
}
