typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

extern s8 game_progress[];
extern u8 party_derived_stats[];
extern void party_refresh_summary(void);

extern u32 event_flag_bits[];
/* words_swap_blocks swaps `size` bytes (as words) between the two buffers; both are
   written, despite the `const` on the second. */
extern void words_swap_blocks(void *a, const void *b, s32 size);

static inline void fn_801F35A0_set(u32 bit)
{
    event_flag_bits[bit >> 5] |= 1 << (bit & 0x1F);
}

static inline void fn_801F35A0_clear(u32 bit)
{
    event_flag_bits[bit >> 5] &= ~(1 << (bit & 0x1F));
}

void party_swap_with_stored_copy(void)
{
    s8 *save = game_progress + 0xC48;
    s8 *party = game_progress + 0x328;
    s32 i;
    s32 member;

    save[6] = party[6];
    save[7] = party[7];
    save[8] = party[8];
    *(s16 *)(save + 0x20) = *(s16 *)(party + 0x20);
    for (i = 0; i < 0x11; i++) {
        save[9 + i] = party[9 + i];
    }
    *(s16 *)(save + 0x20) = *(s16 *)(party + 0x20);
    for (i = 0; i < 4; i++) {
        member = party[i];
        if (member != -1) {
            fn_801F35A0_clear(member + 0x408);
            if (member == 2) {
                game_progress[0xB50] &= ~4;
            }
        }
    }
    words_swap_blocks(party, save, 0x82C);
    party_derived_stats[0x2D4] = 0;
    for (i = 0; i < 4; i++) {
        member = party[i];
        if (member != -1) {
            party_derived_stats[0x2D4]++;
            fn_801F35A0_set(member + 0x408);
            if (member == 2) {
                game_progress[0xB50] |= 4;
            }
        }
    }
    party_refresh_summary();
}
