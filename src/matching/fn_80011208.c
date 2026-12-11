typedef signed char s8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct BattleCameraFadeCharactersNearEyeState {
    s8 index_00;
    char pad_01[0xEB];
    u32 flags_EC;
    u32 flags_F0;
    char pad_F4[0x70];
    f32 value_164;
} BattleCameraFadeCharactersNearEyeState;

typedef struct BattleCameraFadeCharactersNearEyeMiddle {
    char pad_00[0x1C];
    Vec3f position_1C;
    char pad_28[0x24];
    BattleCameraFadeCharactersNearEyeState *state_4C;
} BattleCameraFadeCharactersNearEyeMiddle;

typedef struct BattleCameraFadeCharactersNearEyeObject {
    char pad_00[0x24];
    BattleCameraFadeCharactersNearEyeMiddle *middle_24;
} BattleCameraFadeCharactersNearEyeObject;

extern f32 battle_camera_globals[];
extern BattleCameraFadeCharactersNearEyeObject *battle_character_tasks[];
extern void battle_vector_copy(f32 *source, f32 *destination);
extern f32 battle_distance_3d(f32 *first, f32 *second);
extern f32 lbl_803481B8;
extern f32 lbl_803481BC;
extern f32 lbl_803481C0;
extern f32 lbl_803481C4;
extern f32 lbl_803481C8;
extern f32 lbl_803481CC;

void battle_camera_fade_characters_near_eye(s32 arg0, s32 arg1, s32 arg2)
{
    Vec3f position;

    battle_vector_copy(&battle_camera_globals[0x13], &position.x);
    {
        BattleCameraFadeCharactersNearEyeObject **entries = battle_character_tasks;
        signed char mode = (s8)arg2;
        s8 i;

        for (i = 0; i < 13; i++) {
            BattleCameraFadeCharactersNearEyeObject *object = entries[i];
            BattleCameraFadeCharactersNearEyeMiddle *middle;
            BattleCameraFadeCharactersNearEyeState *state;
            f32 distance;
            f32 radius;
            f32 proposed;
            f32 scale;

            if (object == 0) {
                continue;
            }
            middle = object->middle_24;
            state = middle->state_4C;
            if ((state->flags_F0 & 0x80000000) != 0) {
                continue;
            }
            if ((s8)state->index_00 == (s8)arg0 ||
                (s8)state->index_00 == (s8)arg1) {
                continue;
            }

            position.y = middle->position_1C.y;
            distance = battle_distance_3d(&position.x, &middle->position_1C.x);
            radius = lbl_803481BC;
            if ((state->flags_EC & 0x00200000) != 0) {
                radius *= lbl_803481C0;
            } else {
                radius *= lbl_803481C4;
            }
            distance -= radius;
            if (distance < lbl_803481B8) {
                distance = lbl_803481B8;
            }
            distance /= lbl_803481BC;
            scale = -(lbl_803481C8 - distance);
            if (scale < lbl_803481B8) {
                f32 limit = lbl_803481C0 * scale;
                proposed = state->value_164;
                if (proposed > limit) {
                    proposed = limit;
                }
                if (proposed < lbl_803481CC) {
                    proposed = lbl_803481CC;
                }
            } else {
                proposed = lbl_803481B8;
            }

            if (mode != 1) {
                state->value_164 = proposed;
            } else if (state->value_164 > proposed) {
                state->value_164 = proposed;
            }
        }
    }
}
