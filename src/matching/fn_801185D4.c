typedef unsigned char u8;
typedef unsigned short u16;
typedef int s32;
typedef float f32;

typedef struct PlayerFootstepSoundsObjectInner {
    char pad_00[0x24];
    u16 flags_24;
} PlayerFootstepSoundsObjectInner;

typedef struct PlayerFootstepSoundsObject {
    char pad_000[0x170];
    u16 state_170;
    char pad_172[0x18c - 0x172];
    f32 field_18c;
    f32 field_190;
    char pad_194[0x19c - 0x194];
    s32 field_19c;
    char pad_1a0[0x1b8 - 0x1a0];
    PlayerFootstepSoundsObjectInner *field_1b8;
} PlayerFootstepSoundsObject;

extern f32 player_step_effects[];
extern u8 footstep_sound_ids[8];

void sound_effect_play(s32, s32, s32);

/*
 * Play a step sound when the motion frame (+0x18C) crosses one of two key frames
 * during the listed motion states.
 */
void player_footstep_sounds(PlayerFootstepSoundsObject *arg0) {
    PlayerFootstepSoundsObject *obj;
    u16 state;
    f32 *thresholds;
    s32 i;

    obj = arg0;
    state = obj->state_170;
    if ((state == 2) || (state == 0x17)) {
        /* Key frames {19, 3} in retail. */
        thresholds = player_step_effects;
    } else if (((u16)(state - 3) <= 1) || (state == 0x18) || (state == 0x19)) {
        /* Also {19, 3} in retail. */
        thresholds = &player_step_effects[0x1B];
    } else {
        return;
    }

    for (i = 0; i < 2; i++) {
        f32 threshold = thresholds[i];
        f32 current = obj->field_18c;

        /* Crossed this frame: frame advanced by the rate (+0x190) past the key frame. */
        if ((threshold <= current) && ((obj->field_190 + threshold) > current) && (obj->field_19c == 1)) {
            u16 index = (obj->field_1b8->flags_24 >> 4) & 0xF;

            if (index >= 7) {
                index = 6;
            }
            /* Sound ids 0x1E,0x24,0x1F,0x20,0x21,0x22,0x23. */
            sound_effect_play(0xF, 5, footstep_sound_ids[index]);
        }
    }
}
