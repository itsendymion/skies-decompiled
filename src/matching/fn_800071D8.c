typedef unsigned int u32;
typedef unsigned short u16;
typedef float f32;

typedef struct Anim {
    u32 tracks_00;
    u32 frame_count_04;
    u16 channel_mask_08;
    u16 flags_0A;
} Anim;

typedef struct AnimState {
    u32 tracks_00;
    char pad_04[8];
    f32 frame_0C;
    u32 frame_count_10;
    u32 field_14;
    u32 field_18;
} AnimState;

extern AnimState motion_sampler_state;
extern u16 motion_alternate_keys;
extern u16 motion_channel_mask;
extern u16 motion_cursor_kind;

void motion_sampler_select(Anim *anim, f32 frame) {
    if (anim != 0) {
        if (frame >= (f32)anim->frame_count_04) {
            return;
        }
        motion_cursor_kind = anim->flags_0A & ~0xC0;
        {
            u32 active_flags = anim->flags_0A & 0xC0;
            motion_alternate_keys = ((-active_flags) & ~active_flags) >> 31;
        }
        motion_channel_mask = anim->channel_mask_08;
        motion_sampler_state.tracks_00 = anim->tracks_00;
        motion_sampler_state.frame_count_10 = anim->frame_count_04;
    } else {
        motion_cursor_kind = 0;
        motion_alternate_keys = 0;
        motion_channel_mask = 0;
    }
    motion_sampler_state.frame_0C = frame;
    motion_sampler_state.field_14 = 0;
    motion_sampler_state.field_18 = 0;
}
