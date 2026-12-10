typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

extern s8 game_progress[];
extern u8 party_derived_stats[];
extern u32 event_flag_bits[];

extern void inventory_add_category0(s16 value);
extern void inventory_add_category1(s16 value);
extern void inventory_add_category2(s16 value);
extern void inventory_add_to_list(s16 value, s32 mode);
extern void party_store_reset(void *save);
extern void party_refresh_summary(void);

static inline void fn_801F3148_set(u32 bit)
{
    event_flag_bits[bit >> 5] |= 1 << (bit & 0x1F);
}

/* Adds every counted entry of one save-data category. */
static inline void fn_801F3148_add(s8 *save, s32 offset, s32 entries, void (*add)(s16))
{
    s32 i;
    s8 *table;
    s32 count;
    s16 id;
    s32 n;
    s8 *entry;

    for (i = 0, table = save; i < entries; i++, table += 4) {
        entry = table + offset;
        id = *(s16 *)entry;
        if (id != -1) {
            count = entry[2];
            for (n = 0; n < count; n++) {
                add(id);
            }
        }
    }
}

static inline void fn_801F3148_add_first(s8 *save, s32 offset, s32 entries, void (*add)(s16))
{
    s32 n;
    s16 id;
    s32 count;
    s32 i;
    s8 *table;
    s8 *entry;

    for (i = 0, table = save; i < entries; i++, table += 4) {
        entry = table + offset;
        id = *(s16 *)entry;
        if (id != -1) {
            count = entry[2];
            for (n = 0; n < count; n++) {
                add(id);
            }
        }
    }
}

static inline void fn_801F3148_add_mode(s8 *save, s32 offset, s32 entries, s32 mode)
{
    s32 i;
    s8 *table;
    s32 count;
    s16 id;
    s32 n;
    s8 *entry;

    for (i = 0, table = save; i < entries; i++, table += 4) {
        entry = table + offset;
        id = *(s16 *)entry;
        if (id != -1) {
            count = entry[2];
            for (n = 0; n < count; n++) {
                inventory_add_to_list(id, mode);
            }
        }
    }
}

void save_data_sum_category(void)
{
    s32 n;
    s16 id;
    s32 count;
    s8 *table;
    s8 *party = game_progress + 0x328;
    s8 *save = game_progress + 0xC48;
    s32 i;
    s8 *entry;
    s32 slot;
    s32 pass;
    s8 member;
    s8 *first;
    s8 next;
    s8 *second;
    s8 held;

    *(s32 *)(party + 0x24) += *(s32 *)(save + 0x24);
    party[5] += save[5];
    *(s16 *)(party + 0x1C) += *(s16 *)(save + 0x1C);
    *(s16 *)(party + 0x1E) += *(s16 *)(save + 0x1E);
    *(s32 *)(party + 0x28) += *(s32 *)(save + 0x28);

    for (table = save, i = 0; i < 0x50; i++, table += 4) {
        entry = table + 0x2C;
        id = *(s16 *)entry;
        if (id != -1) {
            count = entry[2];
            for (n = 0; n < count; n++) {
                inventory_add_category0(id);
            }
        }
    }
    fn_801F3148_add_first(save, 0x16C, 0x50, inventory_add_category1);
    fn_801F3148_add(save, 0x2AC, 0x50, inventory_add_category2);
    fn_801F3148_add_mode(save, 0x3EC, 0x50, 3);
    fn_801F3148_add_mode(save, 0x52C, 0x50, 4);
    fn_801F3148_add_mode(save, 0x6E4, 0x28, 5);
    fn_801F3148_add_mode(save, 0x784, 0x28, 6);
    fn_801F3148_add_mode(save, 0x66C, 0x1E, 7);

    for (i = 0; i < 4; i++) {
        member = save[i];
        if (member != -1) {
            for (slot = 0; slot < 4; slot++) {
                if (party[slot] == -1) {
                    if (member == 2) {
                        game_progress[0xB50] |= 4;
                    }
                    fn_801F3148_set(member + 0x408);
                    party_derived_stats[0x2D4]++;
                    party[slot] = member;
                    break;
                }
            }
        }
    }

    for (pass = 0; pass < 4; pass++) {
        for (slot = 0; slot < 3; slot++) {
            first = party + slot;
            second = first + 1;
            held = *first;
            next = *second;
            if (next != -1 && held > next) {
                *first = next;
                *second = held;
            }
        }
    }

    party_store_reset(save);
    party_refresh_summary();
}
