typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef unsigned short u16;
typedef signed short s16;
typedef float f32;

typedef struct BattleAnimationTrackApplyRecordAnim {
    u32 tracks_00;
    u32 frame_count_04;
    u16 channel_mask_08;
    u16 flags_0A;
} BattleAnimationTrackApplyRecordAnim;

extern const u8 animation_record_magic;
extern int fn_8025EF48(const u8 *left, const u8 *right, u32 count);
extern void motion_sampler_select(BattleAnimationTrackApplyRecordAnim *anim, f32 frame);
extern void motion_sampler_position_channel(void *out, u32 flag);
extern void motion_sampler_rotation_channel(void *out, u32 flag);
extern void motion_sampler_scale_channel(void *out, u32 flag);

u32 battle_animation_track_apply_record(void *unused, f32 frame, BattleAnimationTrackApplyRecordAnim *anim,
                void *arg2, void *arg3, void *arg4, s32 index) {
    u32 *records;
    u32 *record;
    u32 mask;
    u32 active_flag;
    s32 is_set;
    u16 flags = anim->flags_0A;
    u16 channel_mask = anim->channel_mask_08 & 7;
    s32 kind = flags & 0xF;

    mask = channel_mask;

    if (kind == 1) {
        return 0;
    }

    if (kind == 2) {
        records = (u32 *)anim->tracks_00;
        record = (u32 *)((u8 *)records + ((s32)(s16)index << 4));
        if (record == 0) {
            return 0;
        }
        is_set = fn_8025EF48((const u8 *)record, &animation_record_magic, 4);
        is_set = (u32)(-is_set | is_set) >> 31;
        if (!is_set) {
            return 0;
        }
        anim->tracks_00 = (u32)record;
        {
            u32 processed = 0;
            active_flag = (anim->flags_0A >> 6) & 1;
            motion_sampler_select(anim, frame);
            if (anim->channel_mask_08 & 1) {
                if (arg2 != 0 && record[0] != 0) {
                    motion_sampler_position_channel(arg2, active_flag);
                } else {
                    mask &= 0xFFFEU;
                }
                processed = 1;
            }
            if (mask & 2) {
                if (arg3 != 0 && record[processed] != 0) {
                    motion_sampler_rotation_channel(arg3, active_flag);
                } else {
                    mask &= 0xFFFDU;
                }
                processed++;
            }
            if (mask & 4) {
                if (arg4 != 0 && record[processed] != 0) {
                    motion_sampler_scale_channel(arg4, active_flag);
                } else {
                    mask &= 0xFFFBU;
                }
            }
        }
        anim->tracks_00 = (u32)records;
    } else if (kind == 3) {
        records = (u32 *)anim->tracks_00;
        record = (u32 *)((u8 *)records + (s32)(s16)index * 0x18);
        if (record == 0) {
            return 0;
        }
        is_set = fn_8025EF48((const u8 *)record, &animation_record_magic, 4);
        is_set = (u32)(-is_set | is_set) >> 31;
        if (!is_set) {
            return 0;
        }
        anim->tracks_00 = (u32)record;
        {
            u32 processed = 0;
            active_flag = (anim->flags_0A >> 6) & 1;
            motion_sampler_select(anim, frame);
            if (anim->channel_mask_08 & 1) {
                if (arg2 != 0 && record[0] != 0) {
                    motion_sampler_position_channel(arg2, active_flag);
                } else {
                    mask &= 0xFFFEU;
                }
                processed = 1;
            }
            if (mask & 2) {
                if (arg3 != 0 && record[processed] != 0) {
                    motion_sampler_rotation_channel(arg3, active_flag);
                } else {
                    mask &= 0xFFFDU;
                }
                processed++;
            }
            if (mask & 4) {
                if (arg4 != 0 && record[processed] != 0) {
                    motion_sampler_scale_channel(arg4, active_flag);
                } else {
                    mask &= 0xFFFBU;
                }
            }
        }
        anim->tracks_00 = (u32)records;
    } else {
        return 0;
    }

    return mask;
}
