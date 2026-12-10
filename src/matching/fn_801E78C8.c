typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
typedef struct Animation { u32 *tracks; u32 frame_count; u16 channel_mask; u16 flags; } Animation;
extern void motion_sampler_select(Animation *, f32);
extern void motion_sampler_position_channel(void *, u32);
extern void motion_sampler_rotation_channel(void *, u32);
extern void motion_sampler_scale_channel(void *, u32);
u32 motion_sample_first_node(Animation *anim, void *position, void *rotation, void *scale, f32 frame)
{
    u32 *record;
    unsigned short active_flag;
    u32 processed;
    u16 flags = anim->flags;
    s32 kind = flags & 0xF;
    u16 channels = anim->channel_mask & 7;
    u32 mask = channels;
    if (kind == 1) {
        if (anim->tracks[0] == 0) return 0;
        active_flag = (flags >> 6) & 1;
        motion_sampler_select(anim, frame);
        if (position != 0 && (mask & 1)) motion_sampler_position_channel(position, active_flag);
        else if (rotation != 0 && (mask & 2)) motion_sampler_rotation_channel(rotation, active_flag);
        else if (scale != 0 && (mask & 4)) motion_sampler_scale_channel(scale, active_flag);
        else mask = 0;
    } else if (kind == 2) {
        record = anim->tracks;
        active_flag = (flags >> 6) & 1;
        processed = 0;
        motion_sampler_select(anim, frame);
        if (anim->channel_mask & 1) {
            if (position != 0 && record[0] != 0) motion_sampler_position_channel(position, active_flag);
            else mask &= 0xFFFEU;
            processed = 1;
        }
        if (mask & 2) {
            if (rotation != 0 && record[processed] != 0) motion_sampler_rotation_channel(rotation, active_flag);
            else mask &= 0xFFFDU;
            processed++;
        }
        if (mask & 4) {
            if (scale != 0 && record[processed] != 0) motion_sampler_scale_channel(scale, active_flag);
            else mask &= 0xFFFBU;
        }
    } else if (kind == 3) {
        /* Same as kind 2, but retail counts the tracks in the kind variable. */
        record = anim->tracks;
        active_flag = (flags >> 6) & 1;
        kind = 0;
        motion_sampler_select(anim, frame);
        if (anim->channel_mask & 1) {
            if (position != 0 && record[0] != 0) motion_sampler_position_channel(position, active_flag);
            else mask &= 0xFFFEU;
            kind = 1;
        }
        if (mask & 2) {
            if (rotation != 0 && record[kind] != 0) motion_sampler_rotation_channel(rotation, active_flag);
            else mask &= 0xFFFDU;
            kind++;
        }
        if (mask & 4) {
            if (scale != 0 && record[kind] != 0) motion_sampler_scale_channel(scale, active_flag);
            else mask &= 0xFFFBU;
        }
    } else return 0;
    return mask;
}
