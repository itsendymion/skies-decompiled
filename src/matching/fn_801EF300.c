typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct PartyWorkOutVyseTitleTitle {
    u8 pad_00[0x19];
    u8 threshold_19;
    u8 pad_1A[8];
} PartyWorkOutVyseTitleTitle;

extern PartyWorkOutVyseTitleTitle vyse_titles[];
typedef struct PartyWorkOutVyseTitleConfig {
    u8 pad_000[0x2DA];
    u8 title_2DA;
} PartyWorkOutVyseTitleConfig;

typedef struct PartyWorkOutVyseTitleParty {
    u8 pad_000[0x348];
    s16 timer_348;
    u8 pad_34A[2];
    s32 gold_34C;
    s32 value_350;
} PartyWorkOutVyseTitleParty;

typedef struct PartyWorkOutVyseTitleSave {
    u8 pad_00[0x33];
    s8 rank_33;
    u8 pad_34[0x1A];
    s8 money_4E[4];
    u8 pad_52[0x17];
    s8 level_69;
    u8 pad_6A[2];
    s8 chapter_6C;
    s8 crew_6D;
} PartyWorkOutVyseTitleSave;

extern PartyWorkOutVyseTitleConfig party_derived_stats;
extern PartyWorkOutVyseTitleParty game_progress;
extern PartyWorkOutVyseTitleSave script_byte_variables;
extern u32 event_flag_bits[];
extern const f32 lbl_8034C118;
extern const f32 lbl_8034C11C;

extern s32 fn_8025A1A4(f32 value);
extern s32 item_category(s16 item);
extern s8 inventory_count_in_list(s16 item, s32 arg);

static inline u8 get_bit_flags(u32 bit)
{
    return (event_flag_bits[bit >> 5] & (1U << (bit & 31))) != 0;
}

static inline s32 count_flags(void)
{
    s32 i;
    s32 total = 0;
    u32 bit;
    u8 flags;

    for (i = 0; i < 0x77; i++) {
        bit = (u32)(i + 0x800);
        flags = get_bit_flags(bit);
        if ((s32)flags == 1) {
            total++;
        }
    }
    return total;
}

u8 party_work_out_vyse_title(void)
{
    s16 level;
    s32 i;
    u32 percent;
    u32 gold;
    u32 missing;
    s32 points;
    s32 found;
    u32 bit;
    s32 count;
    s32 item;
    s16 slot;
    u32 flags;
    PartyWorkOutVyseTitleSave *save;

    party_derived_stats.title_2DA = 0x17;
    level = game_progress.timer_348;
    if (level < 0xE2) {
        for (i = 0; i < 0x18; i++) {
            if (vyse_titles[i].threshold_19 >= level) {
                party_derived_stats.title_2DA = i;
                break;
            }
        }
    } else {
        gold = (u8)script_byte_variables.money_4E[0];
        gold |= (u8)script_byte_variables.money_4E[1] << 8;
        gold |= (u8)script_byte_variables.money_4E[2] << 16;
        gold |= (u8)script_byte_variables.money_4E[3] << 24;
        percent = fn_8025A1A4(lbl_8034C118 * ((f32)count_flags() / lbl_8034C11C));
        missing = 0;
        for (slot = 1; slot < 9; slot++) {
            item = slot + 0x1D6;
            if (inventory_count_in_list(item, item_category(item)) < 1 && slot != 6) {
                missing++;
            }
        }
        save = &script_byte_variables;
        if (save->rank_33 == 'X' && percent == 100 && save->chapter_6C == 8 &&
            ((s32)(event_flag_bits[0x12] >> 10) & 1) == 1) {
            party_derived_stats.title_2DA = 0x0F;
        } else if (script_byte_variables.chapter_6C == 8) {
            party_derived_stats.title_2DA = 0x10;
        } else if (script_byte_variables.rank_33 == 'X' && percent >= 90) {
            party_derived_stats.title_2DA = 0x11;
        } else if (script_byte_variables.crew_6D >= 12 && ((s32)(event_flag_bits[0x39] >> 7) & 1) == 1 &&
                   ((s32)(event_flag_bits[0x39] >> 8) & 1) == 1 && ((s32)(event_flag_bits[0x39] >> 9) & 1) == 1 &&
                   ((s32)(event_flag_bits[0x39] >> 10) & 1) == 1) {
            party_derived_stats.title_2DA = 0x12;
        } else if (gold > 1000) {
            party_derived_stats.title_2DA = 0x13;
        } else if (game_progress.value_350 >= 2500) {
            party_derived_stats.title_2DA = 0x14;
        } else if (game_progress.gold_34C >= 1000000 && missing == 0) {
            party_derived_stats.title_2DA = 0x15;
        } else {
            count = 0;
            for (bit = 0x40F; bit < 0x425; bit++) {
                flags = 1U << (bit & 31);
                flags = (event_flag_bits[bit >> 5] & flags) != 0;
                if (flags == 0) {
                    count++;
                }
            }
            if (count == 0) {
                party_derived_stats.title_2DA = 0x16;
            } else {
                party_derived_stats.title_2DA = 0x0E;
            }
        }
        points = 0;
        found = 0;
        if (percent >= 90) {
            points++;
        }
        if (save->rank_33 == 'X') {
            points++;
        }
        if (script_byte_variables.chapter_6C == 8) {
            points++;
        }
        if (script_byte_variables.crew_6D >= 12 && ((s32)(event_flag_bits[0x39] >> 7) & 1) == 1 &&
            ((s32)(event_flag_bits[0x39] >> 8) & 1) == 1 && ((s32)(event_flag_bits[0x39] >> 9) & 1) == 1 &&
            ((s32)(event_flag_bits[0x39] >> 10) & 1) == 1) {
            points++;
        }
        if (game_progress.value_350 >= 2500) {
            points++;
        }
        for (bit = 0x40F; bit < 0x425; bit++) {
            flags = 1U << (bit & 31);
            flags = (event_flag_bits[bit >> 5] & flags) != 0;
            if (flags != 0) {
                found++;
            }
        }
        if (found == 22) {
            points++;
        }
        if (points == 6) {
            event_flag_bits[0x22] |= 0x100;
            event_flag_bits[0x59] |= 4;
            event_flag_bits[0x59] |= 0x10;
        }
    }
    if (script_byte_variables.level_69 == 1) {
        party_derived_stats.title_2DA = 0x17;
    }
    return party_derived_stats.title_2DA;
}
