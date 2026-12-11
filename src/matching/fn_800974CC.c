typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct CameraBasisToRotationState {
    s16 kind;
    s16 flags;
    u8 pad4[0x8];
    f32 vec0_x;
    f32 vec0_y;
    f32 vec0_z;
    u8 pad18[0x18];
    f32 field_30;
    f32 field_34;
    f32 field_38;
    u32 field_3c;
    u8 pad40[0x18];
    f32 field_58;
    f32 field_5c;
    f32 field_60;
    f32 field_64;
    f32 field_68;
    f32 field_6c;
    u32 field_70;
    u32 field_74;
    u32 field_78;
    u8 pad7c[0x18];
    u8 field_94[0xC];
    u8 field_a0[0xC];
    f32 vec1_x;
    f32 vec1_y;
    f32 vec1_z;
    u8 padb8[0x18];
    f32 field_d0;
    f32 field_d4;
    s32 field_d8;
    u8 paddc[0xA];
    s16 field_e6;
    u8 pade8[0x18];
    s32 field_100;
    u8 pad104[0x68];
    u8 saved_kind;
    u8 saved_flags;
    s16 saved_e6;
    f32 saved_vec_x;
    f32 saved_vec_y;
    f32 saved_vec_z;
    f32 saved_30;
    f32 saved_34;
    f32 saved_38;
    u32 saved_3c;
    f32 saved_58;
    f32 saved_5c;
    f32 saved_60;
    f32 saved_64;
    f32 saved_68;
    f32 saved_6c;
    u32 saved_70;
    u32 saved_74;
    u32 saved_78;
    u8 saved_a0[0xC];
    f32 saved_d4;
    s16 saved_d8;
    s16 saved_100;
    f32 saved_d0;
} CameraBasisToRotationState;

/* Convert the basis vectors +0x94/+0xA0 into three rotation words. */
extern void rotation_along_direction_with_roll(void *arg0, void *arg1, void *arg2);

/* Snapshots the current camera mode into +0x16C..+0x1C8 before camera_apply_view_request
 * switches to a new kind; camera_basis_rebuild restores it. */
void camera_basis_to_rotation(CameraBasisToRotationState *state) {
    s16 kind = state->kind;

    if (kind != 0) {
        state->saved_kind = kind;
        state->saved_flags = state->flags & 0xA;
        state->saved_e6 = state->field_e6;
        /* Kind 6 saves the alternate vector at +0xAC instead of +0x0C. */
        if (state->kind == 6) {
            state->saved_vec_x = state->vec1_x;
            state->saved_vec_y = state->vec1_y;
            state->saved_vec_z = state->vec1_z;
        } else {
            state->saved_vec_x = state->vec0_x;
            state->saved_vec_y = state->vec0_y;
            state->saved_vec_z = state->vec0_z;
        }
        state->saved_30 = state->field_30;
        state->saved_34 = state->field_34;
        state->saved_38 = state->field_38;
        state->saved_3c = state->field_3c;
        state->saved_58 = state->field_58;
        state->saved_5c = state->field_5c;
        state->saved_60 = state->field_60;
        state->saved_64 = state->field_64;
        state->saved_68 = state->field_68;
        state->saved_6c = state->field_6c;
        state->saved_70 = state->field_70;
        state->saved_74 = state->field_74;
        state->saved_78 = state->field_78;
        rotation_along_direction_with_roll(state->saved_a0, state->field_94, state->field_a0);
        state->saved_d4 = state->field_d4;
        /* The 32-bit +0xD8 and +0x100 are saved as halfwords. */
        state->saved_d8 = state->field_d8;
        state->saved_100 = state->field_100;
        state->saved_d0 = state->field_d0;
    } else {
        state->saved_kind = 0;
    }
    state->flags &= ~4;
}
