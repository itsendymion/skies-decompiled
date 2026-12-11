typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct BattleAnimationTrackCopyRecord16 {
    u32 words_00[4];
} BattleAnimationTrackCopyRecord16;

typedef struct BattleAnimationTrackCopyRecord24 {
    u32 words_00[6];
} BattleAnimationTrackCopyRecord24;

typedef struct BattleAnimationTrackCopySet {
    void *entries_00;
    u32 word_04;
    u16 half_08;
    u16 format_0A;
} BattleAnimationTrackCopySet;

extern s32 arena_allocate_filled(void **entries, s32 size, u8 mode);

void battle_animation_track_copy(BattleAnimationTrackCopySet *source, BattleAnimationTrackCopySet *destination, s16 count)
{
    s32 i;
    u32 format;
    BattleAnimationTrackCopyRecord16 *dst16;
    BattleAnimationTrackCopyRecord16 *src16;
    BattleAnimationTrackCopyRecord24 *dst24;
    BattleAnimationTrackCopyRecord24 *src24;

    format = source->format_0A & 0xF;
    *destination = *source;
    switch (format) {
    case 2:
        arena_allocate_filled(&destination->entries_00, count * 16, 0);
        dst16 = destination->entries_00;
        src16 = source->entries_00;
        for (i = 0; i < count; i++) {
            dst16[i] = src16[i];
        }
        break;
    case 3:
        arena_allocate_filled(&destination->entries_00, count * 24, 0);
        dst24 = destination->entries_00;
        src24 = source->entries_00;
        for (i = 0; i < count; i++) {
            dst24[i] = src24[i];
        }
        break;
    }
}
