typedef signed char s8;
typedef signed int s32;
typedef unsigned int u32;

extern u32 event_flag_bits[];

extern s32 ship_stats_selector_id_valid(s32 id);
extern void ship_stats_selectors_apply_shared(void);

static inline s32 partner_pending(s32 id)
{
    u32 flag;
    u32 bit;
    u32 mask;
    s32 pending = 0;

    if (ship_stats_selector_id_valid(id) != 0) {
        bit = (s8)(id ^ 1) + 0x425;
        mask = 1 << (bit & 0x1F);
        flag = event_flag_bits[bit >> 5] & mask;
        flag = flag != 0;
        if (!flag) {
            pending = 1;
        }
    }
    return pending;
}

void flag_40f_set_with_partner(s32 id)
{
    u32 bit;
    s32 pending;

    if (ship_stats_selector_id_valid(id) == 0) {
        return;
    }
    bit = id + 0x40F;
    event_flag_bits[bit >> 5] |= 1 << (bit & 0x1F);
    if (ship_stats_selector_id_valid(id) != 0) {
        pending = partner_pending(id);
        if (pending != 0 && ship_stats_selector_id_valid(id) != 0) {
            bit = id + 0x425;
            event_flag_bits[bit >> 5] |= 1 << (bit & 0x1F);
        }
    }
    ship_stats_selectors_apply_shared();
}
