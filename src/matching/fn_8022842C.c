typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct AnimTrack {
    s32 flags_00;
    u8 pad_04[4];
    f32 value_08;
    f32 *out_0c;
    u8 pad_10[0x0C];
    f32 end_1c;
    u8 pad_20[0x3C];
} AnimTrack;

typedef struct AnimSet {
    u32 flags_00;
    u8 pad_04[2];
    s16 duration_06;
    f32 progress_08;
    f32 step_0c;
    u8 pad_10[4];
    s16 count_14;
    u8 pad_16[2];
    AnimTrack *tracks_18;
} AnimSet;

extern void interp_track_step(AnimTrack *track, f32 progress);

/*
 * Advances an interpolation set by one step. Returns 1 while running, 0 on
 * the step that finishes it (flag 2 set, tracks snapped to their end value)
 * and -1 when it is already past the end.
 */
s32 interp_set_step(AnimSet *set) {
    s32 i;
    AnimTrack *track;
    s32 count;
    f32 progress;

    if (set->progress_08 > set->duration_06) {
        return -1;
    }

    set->progress_08 += set->step_0c;
    count = set->count_14;
    progress = set->progress_08 / set->duration_06;

    if (count < 0) {
        return -1;
    }

    track = set->tracks_18;
    for (i = 0; i < count; i++, track++) {
        if (track->flags_00 != 0) {
            interp_track_step(track, progress);
        }
    }

    if (set->progress_08 >= set->duration_06) {
        /* Finished. */
        set->flags_00 |= 2;

        track = set->tracks_18;
        for (i = 0; i < count; i++, track++) {
            if (track->flags_00 != 0) {
                track->value_08 = track->end_1c;
                if (track->out_0c != 0) {
                    *track->out_0c = track->value_08;
                }
            }
        }

        return 0;
    }

    return 1;
}
