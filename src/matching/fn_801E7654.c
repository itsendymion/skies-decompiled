typedef float f32;
typedef double f64;
typedef signed int s32;
typedef unsigned int u32;
typedef unsigned short u16;

typedef struct MotionSampleCameraAnim {
    void *tracks_00;
    u32 frame_count_04;
    u16 channel_mask_08;
    u16 flags_0A;
} MotionSampleCameraAnim;

typedef struct MotionSampleCameraVec3f {
    f32 x;
    f32 y;
    f32 z;
} MotionSampleCameraVec3f;

extern f64 lbl_8034C018;

extern void motion_sampler_select(MotionSampleCameraAnim *anim, f32 frame);
extern void motion_sampler_position_channel(void *out, u32 flag);

/*
 * Samples a camera animation at frame: channel 0 interpolates the eye,
 * channel 6 copies the target key, channels 7/8 copy integer keys. Returns
 * the number of enabled channels.
 */
u16 motion_sample_camera(MotionSampleCameraAnim *anim, f32 frame, void *arg2, MotionSampleCameraVec3f *arg3, s32 *arg4, s32 *arg5) {
    u32 *base_track_ptrs;
    u32 *base_track_counts;
    u32 *track_ptrs;
    u32 *track_counts;
    u16 flags;
    s32 kind;
    u32 active_flag;
    s32 channel;
    s32 processed;

    flags = anim->flags_0A;
    /* Kinds 1..5 give the count-table offset; others leave it unset. */
    kind = flags & 0xF;
    if (kind == 1) {
        u32 base = (u32)anim->tracks_00;
        base_track_ptrs = (u32 *)base;
        base_track_counts = (u32 *)(base + 4);
    } else if (kind == 2) {
        u32 base = (u32)anim->tracks_00;
        base_track_ptrs = (u32 *)base;
        base_track_counts = (u32 *)(base + 8);
    } else if (kind == 3) {
        u32 base = (u32)anim->tracks_00;
        base_track_ptrs = (u32 *)base;
        base_track_counts = (u32 *)(base + 0xC);
    } else if (kind == 4) {
        u32 base = (u32)anim->tracks_00;
        base_track_ptrs = (u32 *)base;
        base_track_counts = (u32 *)(base + 0x10);
    } else if (kind == 5) {
        u32 base = (u32)anim->tracks_00;
        base_track_ptrs = (u32 *)base;
        base_track_counts = (u32 *)(base + 0x14);
    }

    /* Interpolator index: 0 = linear, 1 = spline. */
    active_flag = (flags >> 6) & 1;
    motion_sampler_select(anim, frame);

    track_ptrs = base_track_ptrs;
    track_counts = base_track_counts;
    processed = 0;
    channel = 0;
    while (channel < 0xC) {
        if (anim->channel_mask_08 & (1U << channel)) {
            switch (channel) {
            case 0:
                motion_sampler_position_channel(arg2, active_flag);
                break;
            /* Stepped lookups: index = frame * count / frame_count, unclamped. */
            case 6: {
                u32 count = *track_counts;
                u32 table = *track_ptrs;
                s32 index = (s32)(frame * ((f32)count / (f32)anim->frame_count_04));
                MotionSampleCameraVec3f *src = (MotionSampleCameraVec3f *)(table + ((u32)index << 4) + 4);

                arg3->x = src->x;
                arg3->y = src->y;
                arg3->z = src->z;
                break;
            }
            case 7: {
                u32 count = *track_counts;
                u32 table = *track_ptrs;
                s32 index = (s32)(frame * ((f32)count / (f32)anim->frame_count_04));

                *arg4 = *(s32 *)(table + ((u32)index << 3) + 4);
                break;
            }
            case 8: {
                u32 count = *track_counts;
                u32 table = *track_ptrs;
                s32 index = (s32)(frame * ((f32)count / (f32)anim->frame_count_04));

                *arg5 = *(s32 *)(table + ((u32)index << 3) + 4);
                break;
            }
            }
            track_ptrs++;
            track_counts++;
            processed++;
        }
        channel++;
    }

    return processed;
}
