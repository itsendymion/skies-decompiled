typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;

typedef struct ChorusSource {
    s32 *destination;
    s32 *sample_base;
    s32 *history;
    u32 position_low;
    u32 position_high;
    u32 pitch_low;
    u32 pitch_high;
    u32 trigger;
    u32 target;
} ChorusSource;

typedef struct ChorusWork {
    s32 *last_left[3];
    s32 *last_right[3];
    s32 *last_surround[3];
    u8 current_last;
    s32 old_left[4];
    s32 old_right[4];
    s32 old_surround[4];
    u32 current_position_low;
    u32 current_position_high;
    s32 pitch_offset;
    u32 pitch_offset_period_count;
    u32 pitch_offset_period;
    ChorusSource source;
} ChorusWork;

typedef struct Chorus {
    ChorusWork work;
    u32 base_delay;
    u32 variation;
    u32 period;
} Chorus;

extern void *fn_802855BC(u32 size);

static inline int update_settings(Chorus *chorus)
{
    chorus->work.current_position_high =
        0x140 - ((chorus->base_delay - 5) << 5);
    chorus->work.current_position_low = 0;
    chorus->work.current_position_high =
        (chorus->work.current_position_high +
         (chorus->work.current_last - 1) * 0xA0) %
        0x1E0;
    chorus->work.pitch_offset_period = ((chorus->period / 5) + 1) & ~1;
    chorus->work.pitch_offset_period_count =
        chorus->work.pitch_offset_period >> 1;
    chorus->work.pitch_offset =
        (chorus->variation << 16) /
        (chorus->work.pitch_offset_period * 5);
    return 1;
}

int fn_80286CC0(Chorus *chorus)
{
    u32 index;
    s32 *last_left;
    s32 *last_right;
    s32 *last_surround;

    chorus->work.last_left[0] = fn_802855BC(0x1680);

    if (chorus->work.last_left[0] != 0) {
        chorus->work.last_right[0] =
            chorus->work.last_left[0] + 0x1E0;
        chorus->work.last_surround[0] =
            chorus->work.last_right[0] + 0x1E0;

        for (index = 1; index < 3; ++index) {
            chorus->work.last_left[index] =
                chorus->work.last_left[0] + index * 0xA0;
            chorus->work.last_right[index] =
                chorus->work.last_right[0] + index * 0xA0;
            chorus->work.last_surround[index] =
                chorus->work.last_surround[0] + index * 0xA0;
        }

        last_left = chorus->work.last_left[0];
        last_right = chorus->work.last_right[0];
        last_surround = chorus->work.last_surround[0];
        for (index = 0; index < 0x140; ++index) {
            *last_left++ = 0;
            *last_right++ = 0;
            *last_surround++ = 0;
        }

        chorus->work.current_last = 1;
        chorus->work.old_left[0] =
            chorus->work.old_left[1] =
            chorus->work.old_left[2] =
            chorus->work.old_left[3] = 0;
        chorus->work.old_right[0] =
            chorus->work.old_right[1] =
            chorus->work.old_right[2] =
            chorus->work.old_right[3] = 0;
        chorus->work.old_surround[0] =
            chorus->work.old_surround[1] =
            chorus->work.old_surround[2] =
            chorus->work.old_surround[3] = 0;
        chorus->work.source.trigger = 0x1E0;
        chorus->work.source.target = 0;
        return update_settings(chorus);
    }

    return 0;
}
