/* Dolphin SDK integer types: u32 is unsigned long (dolphin/types.h), and the
 * SDK's CARDSrand takes an unsigned int seed. With these declared types the
 * compiler keeps retail's store/reload pairs around each inlined
 * CARDSrand/CARDRand; with an unsigned int seed variable, or a u32 CARDSrand
 * parameter, it forwards the stored value instead. */
typedef unsigned long u32;
typedef signed long s32;

/* CARDUnlock `next`: the CARDRand linear-congruential seed. */
extern u32 lbl_80346930;

u32 OSGetTick(void);

static inline int CARDRand(void) {
    lbl_80346930 = (lbl_80346930 * 0x41C64E6D) + 0x3039;
    return (lbl_80346930 / 0x10000) & 0x7FFF;
}

static inline void CARDSrand(unsigned int seed) {
    lbl_80346930 = seed;
}

/* DummyLen: a random dummy transfer length in [4, 32], retrying up to ten
 * times with a re-seeded generator while the draw is below 4. */
s32 fn_80245E78(void) {
    u32 tick;
    u32 shift;
    s32 value;
    u32 count;

    shift = 1;
    count = 0;
    tick = OSGetTick();
    CARDSrand(tick);

    value = CARDRand();
    value &= 0x1F;
    value += 1;
    while (value < 4 && count < 10) {
        tick = OSGetTick();
        value = (s32)(tick << shift);
        shift++;
        if (shift > 16) {
            shift = 1;
        }
        CARDSrand((u32)value);
        value = CARDRand();
        value &= 0x1F;
        value += 1;
        count++;
    }

    if (value < 4) {
        value = 4;
    }
    return value;
}
