typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef float f32;
typedef double f64;

extern s8 game_progress[];

s32 party_is_healthy(void)
{
    s32 maximum = 0;
    s32 current = 0;
    s32 i;
    s8 slot;
    s8 *member;
    s16 hp;
    s16 limit;

    for (i = 0; i < 5; i++) {
        slot = game_progress[0x328 + i];
        if (slot == -1) {
            continue;
        }
        member = game_progress + slot * 0x5C;
        limit = *(s16 *)(member + 0x1A);
        hp = *(s16 *)(member + 0x18);
        if ((f32)hp / (f32)limit < 0.25f) {
            return 0;
        }
        maximum += limit;
        current += hp;
    }
    return !((f32)current / (f32)maximum < 0.63);
}
