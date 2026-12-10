typedef signed int s32;
typedef unsigned int u32;

extern u32 event_flag_bits[];

/* Bit test on the global flag words. */
#define FN80194CC8_FLAG(n) (event_flag_bits[(u32)(n) >> 5] & (1 << ((u32)(n) & 0x1F)))

/* Counts how many of the eight flags 0xAC8..0xACF are set. The switch keeps
 * retail's normalised truth value and branch (an `if` folds into an add). */
s32 flags_ac8_count_set(void)
{
    s32 count;
    s32 i;

    count = 0;
    for (i = 0; i < 8; i++) {
        switch (FN80194CC8_FLAG(i + 0xAC8) != 0) {
        case 0:
            break;
        default:
            count++;
            break;
        }
    }
    return count;
}
