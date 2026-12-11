typedef signed char s8;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct BattleCharacterScaledPositionState {
    s8 kind_00;
    u8 pad_01[0xEB];
    u32 flags_EC;
    u8 pad_F0[0x6C];
    f32 height_15C;
} BattleCharacterScaledPositionState;

typedef struct BattleCharacterScaledPositionMiddle {
    u8 pad_00[0x1C];
    Vec3f position_1C;
    u32 rotation_28;
    u8 pad_2C[0x20];
    BattleCharacterScaledPositionState *state_4C;
} BattleCharacterScaledPositionMiddle;

typedef struct BattleCharacterScaledPositionObject {
    u8 pad_00[0x24];
    BattleCharacterScaledPositionMiddle *middle_24;
} BattleCharacterScaledPositionObject;

extern BattleCharacterScaledPositionObject *battle_character_tasks[14];
extern const f32 lbl_803482D0;
extern const f32 lbl_803482D4;
extern const f32 lbl_803482D8;

extern void vector_z_rotate_by_mode(Vec3f *value, int mode, f32 x, f32 z, f32 y);
extern void battle_point_rotate_degrees(Vec3f *input, Vec3f *output, u32 *rotation);

static inline BattleCharacterScaledPositionObject *find_object(s8 kind)
{
    s8 index;

    for (index = 0; index < 14; index++) {
        BattleCharacterScaledPositionObject *candidate = battle_character_tasks[index];

        if (candidate != 0 &&
            candidate->middle_24->state_4C->kind_00 == kind) {
            return battle_character_tasks[index];
        }
    }
    return 0;
}

static inline BattleCharacterScaledPositionObject *find_object_or_default(s8 kind)
{
    BattleCharacterScaledPositionObject *selected = find_object(kind);

    return selected != 0 ? selected : find_object(0);
}

void battle_character_scaled_position(Vec3f *current, s8 kind, void *source, f32 value,
                 f32 scale)
{
    BattleCharacterScaledPositionObject *selected = find_object_or_default(kind);
    BattleCharacterScaledPositionState *state = selected->middle_24->state_4C;
    f32 factor;
    Vec3f local;

    if (scale != lbl_803482D0) {
        factor = scale;
    } else {
        factor = lbl_803482D4;
        if ((state->flags_EC & 0x00200000u) != 0) {
            factor *= lbl_803482D8;
        }
    }

    vector_z_rotate_by_mode(&local, 0, 0.0f, value, factor);
    battle_point_rotate_degrees(&local, current, &selected->middle_24->rotation_28);
    current->x += selected->middle_24->position_1C.x;
    current->y = state->height_15C;
    current->z += selected->middle_24->position_1C.z;
}
