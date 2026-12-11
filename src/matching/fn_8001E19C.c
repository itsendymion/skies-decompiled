typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct BattleCharacterAngleAndScaledVectorState {
    char pad_00[0x1C];
    Vec3f vector_1C;
} BattleCharacterAngleAndScaledVectorState;

typedef struct BattleCharacterAngleAndScaledVectorObject {
    char pad_00[0x24];
    BattleCharacterAngleAndScaledVectorState *state_24;
} BattleCharacterAngleAndScaledVectorObject;

extern void battle_vector_copy(Vec3f *source, Vec3f *destination);
extern void position_offset_along_angles(Vec3f *output, Vec3f *position, f32 scale,
                        void *angles);
extern void direction_angles_from_a_to_b(void *context, Vec3f *previous, Vec3f *current);

void battle_character_angle_and_scaled_vector(Vec3f *arg0, Vec3f *arg1, BattleCharacterAngleAndScaledVectorObject *arg2,
                 Vec3f *arg3)
{
    Vec3f source;
    Vec3f copy;
    Vec3f position;
    Vec3f angles;

    battle_vector_copy(&arg2->state_24->vector_1C, &position);
    position.y += arg0->y;
    battle_vector_copy(arg3, &source);
    direction_angles_from_a_to_b(&angles, arg3, &position);
    position_offset_along_angles(arg1, &position, arg0->x, &angles);
    battle_vector_copy(arg1, &copy);
}
