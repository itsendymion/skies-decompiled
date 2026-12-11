typedef signed char s8;
typedef signed short s16;
typedef unsigned int u32;
typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct BattleCharactersBoundingSquareState {
    char pad_00[0xEC];
    u32 flags_EC;
    char pad_F0[0x4C];
    Vec3f position_13C;
    char pad_148[0x14];
    f32 radius_15C;
} BattleCharactersBoundingSquareState;

typedef struct BattleCharactersBoundingSquareMiddle {
    char pad_00[0x10];
    void *probe_10;
    char pad_14[0x08];
    Vec3f position_1C;
    char pad_28[0x24];
    BattleCharactersBoundingSquareState *state_4C;
} BattleCharactersBoundingSquareMiddle;

typedef struct BattleCharactersBoundingSquareEntry {
    char pad_00[0x24];
    BattleCharactersBoundingSquareMiddle *middle_24;
} BattleCharactersBoundingSquareEntry;

extern BattleCharactersBoundingSquareEntry *battle_character_tasks[];
extern f32 lbl_803481BC;
extern f32 lbl_803481CC;
extern f32 lbl_803481D0;
extern f32 lbl_803481D4;
extern f32 lbl_803481D8;
extern f32 lbl_803481DC;
extern int battle_name_classify_six_pairs(char *probe);
extern void battle_vector_copy(Vec3f *source, Vec3f *destination);

f32 battle_characters_bounding_square(Vec3f *output, f32 *width_output, f32 *depth_output,
                s8 use_state_position)
{
    f32 min_z;
    f32 max_x;
    f32 min_x;
    f32 max_z;
    f32 max_radius;
    BattleCharactersBoundingSquareEntry *entry;
    BattleCharactersBoundingSquareState *state;
    BattleCharactersBoundingSquareMiddle *middle;
    s16 index;

    max_z = max_x = lbl_803481D0;
    min_z = min_x = lbl_803481D4;
    max_radius = 0.0f;
    for (index = 0; index < 12; index++) {
        entry = battle_character_tasks[index];

        if (entry != 0) {
            state = entry->middle_24->state_4C;

            if ((state->flags_EC & 0x100) == 0 ||
                (s8)battle_name_classify_six_pairs((char *)entry->middle_24->probe_10 + 0xC) >= 0) {
                Vec3f position;
                f32 radius;

                middle = entry->middle_24;

                if (use_state_position == 0) {
                    battle_vector_copy(&middle->position_1C, &position);
                } else {
                    battle_vector_copy(&state->position_13C, &position);
                }

                if ((state->flags_EC & 0x00200000) != 0) {
                    radius = lbl_803481D8;
                } else {
                    radius = lbl_803481BC;
                }

                if (position.x + radius > max_x) {
                    max_x = position.x + radius;
                }
                if (position.x - radius < min_x) {
                    min_x = position.x - radius;
                }
                if (position.z + radius > max_z) {
                    max_z = position.z + radius;
                }
                if (position.z - radius < min_z) {
                    min_z = position.z - radius;
                }
                if (max_radius < state->radius_15C) {
                    max_radius = state->radius_15C;
                }
            }
        }
    }

    {
        f32 width = max_x - min_x;
        f32 depth;

        if (width < 0.0f) {
            width = lbl_803481CC * width;
        }
        depth = max_z - min_z;
        if (depth < 0.0f) {
            depth = lbl_803481CC * depth;
        }

        width *= lbl_803481DC;
        depth *= lbl_803481DC;
        *width_output = width;
        *depth_output = depth;
        output->x = min_x + width;
        output->z = min_z + depth;
        output->y = 0.0f;
    }

    return max_radius;
}
