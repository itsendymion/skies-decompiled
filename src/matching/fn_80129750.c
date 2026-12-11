typedef signed short s16;
typedef signed int s32;
typedef float f32;

typedef struct ShipOwnerApplyTransformAndActionOwner ShipOwnerApplyTransformAndActionOwner;
typedef struct ShipOwnerApplyTransformAndActionState {
    unsigned char pad_00[0x24];
    ShipOwnerApplyTransformAndActionOwner *owner_24;
} ShipOwnerApplyTransformAndActionState;

struct ShipOwnerApplyTransformAndActionOwner {
    unsigned char pad_00[0x38];
    f32 value_38;
    f32 value_3C;
    f32 value_40;
    s32 value_44;
    s32 value_48;
    s32 value_4C;
    f32 value_50;
    f32 value_54;
    f32 value_58;
    unsigned char pad_5C[0x58];
    f32 value_B4;
    f32 value_B8;
    f32 value_BC;
    unsigned char pad_C0[0xAC];
    s16 value_16C;
    s16 value_16E;
};

extern void render_matrix_translate(void *object, f32 value0, f32 value1, f32 value2);
extern void matrix_rotate_by_mode_masked(void *object, s16 value, s32 value0, s32 value1, s32 value2);
extern void render_matrix_rotate_yxz(void *object, s32 value0, s32 value1, s32 value2);
extern void matrix_rotate_by_object_mode(void *object, ShipOwnerApplyTransformAndActionOwner *owner);
extern void render_matrix_scale(void *object, f32 value0, f32 value1, f32 value2);

void ship_owner_apply_transform_and_action(void *object, ShipOwnerApplyTransformAndActionState *state)
{
    ShipOwnerApplyTransformAndActionOwner *owner = state->owner_24;

    if (owner->value_16C == 0) {
        render_matrix_translate(object, owner->value_38, owner->value_3C, owner->value_40);
        matrix_rotate_by_mode_masked(object,
                    owner->value_16E,
                    owner->value_44,
                    owner->value_48,
                    owner->value_4C);
    } else {
        render_matrix_translate(object, owner->value_38, owner->value_3C, owner->value_40);
        render_matrix_rotate_yxz(object, owner->value_44, owner->value_48, owner->value_4C);
        render_matrix_translate(object, owner->value_B4, owner->value_B8, owner->value_BC);
        matrix_rotate_by_object_mode(object, owner);
    }

    render_matrix_scale(object, owner->value_50, owner->value_54, owner->value_58);
}
