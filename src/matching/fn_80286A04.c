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

typedef struct AuxBufferUpdate {
    s32 *left;
    s32 *right;
    s32 *surround;
} AuxBufferUpdate;

extern void fn_80286680(ChorusSource *source);
extern void fn_80286818(ChorusSource *source);

void fn_80286A04(u8 reason, AuxBufferUpdate *buffers, Chorus *chorus)
{
    s32 *left_destination;
    s32 *right_destination;
    s32 *surround_destination;
    s32 *left_source;
    s32 *right_source;
    s32 *surround_source;
    u32 index;
    u8 next_current_last;

    switch (reason) {
    case 0:
        next_current_last = (chorus->work.current_last + 1) % 3;
        left_destination = chorus->work.last_left[next_current_last];
        right_destination = chorus->work.last_right[next_current_last];
        surround_destination =
            chorus->work.last_surround[next_current_last];
        left_source = buffers->left;
        right_source = buffers->right;
        surround_source = buffers->surround;

        for (index = 0; index < 160; ++index) {
            *left_destination = *left_source++;
            ++left_destination;
            *right_destination = *right_source++;
            ++right_destination;
            *surround_destination = *surround_source++;
            ++surround_destination;
        }

        chorus->work.source.pitch_high =
            (chorus->work.pitch_offset >> 16) + 1;
        chorus->work.source.pitch_low =
            (chorus->work.pitch_offset & 0xFFFF) << 16;
        if (--chorus->work.pitch_offset_period_count == 0) {
            chorus->work.pitch_offset_period_count =
                chorus->work.pitch_offset_period;
            chorus->work.pitch_offset = -chorus->work.pitch_offset;
        }

        for (index = 0; index < 3; ++index) {
            chorus->work.source.position_high =
                chorus->work.current_position_high;
            chorus->work.source.position_low =
                chorus->work.current_position_low;

            switch (index) {
            case 0:
                chorus->work.source.sample_base =
                    chorus->work.last_left[0];
                chorus->work.source.destination = buffers->left;
                chorus->work.source.history = chorus->work.old_left;
                break;
            case 1:
                chorus->work.source.sample_base =
                    chorus->work.last_right[0];
                chorus->work.source.destination = buffers->right;
                chorus->work.source.history = chorus->work.old_right;
                break;
            case 2:
                chorus->work.source.sample_base =
                    chorus->work.last_surround[0];
                chorus->work.source.destination = buffers->surround;
                chorus->work.source.history = chorus->work.old_surround;
                break;
            }

            switch (chorus->work.source.pitch_high) {
            case 0:
                fn_80286680(&chorus->work.source);
                break;
            case 1:
                fn_80286818(&chorus->work.source);
                break;
            }
        }

        chorus->work.current_position_high =
            chorus->work.source.position_high % 480;
        chorus->work.current_position_low =
            chorus->work.source.position_low;
        chorus->work.current_last = next_current_last;
        break;
    case 1:
        break;
    default:
        break;
    }
}
