typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct UnlockChoice {
    s32 result;
    u32 bit;
} UnlockChoice;

extern UnlockChoice script_unlock_choices[];
extern u32 event_flag_bits[];

static inline u8 bit_is_set(u32 bit)
{
    return (event_flag_bits[bit >> 5] & (1U << (bit & 0x1F))) != 0;
}

s32 script_unlock_choice_highest(void)
{
    s32 index;
    s32 is_set;
    u32 bit;

    for (index = 19; index >= 0; index--) {
        bit = script_unlock_choices[index].bit;
        is_set = bit_is_set(bit);
        if (is_set == 1 && index >= 0) {
            return script_unlock_choices[index].result;
        }
    }
    return 0;
}
