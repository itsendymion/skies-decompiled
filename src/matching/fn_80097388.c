typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct CameraBasisRebuildState {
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
    s32 field_104;
    u8 pad108[0x64];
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
    u16 saved_d8;
    u16 saved_100;
    f32 saved_d0;
} CameraBasisRebuildState;

extern char camera_basis_rebuild_message[];

extern void debug_print_compiled_out(char *fmt, ...);
/* Rebuild the basis vectors +0x94/+0xA0 from the saved rotation words. */
extern void rotation_turn_fixed_pair(void *arg0, void *arg1, void *arg2);

/* Restores the camera mode snapshot taken by camera_basis_to_rotation (+0x16C..+0x1C8).
 * camera_apply_view_request calls it for requested kinds >= 15 ("return to previous mode").
 * Kinds 0 and 7 are not restorable and become kind 0. */
void camera_basis_rebuild(CameraBasisRebuildState *state) {
    s16 kind;
    u16 copy_100;

    if ((s8)state->saved_kind >= 0xF) {
        /* "ERROR(retC): NO RETURN CAMERA MODE"; empty diagnostic, execution continues. */
        debug_print_compiled_out(camera_basis_rebuild_message);
    }

    state->kind = (s8)state->saved_kind;
    kind = state->kind;

    if (kind != 0 && kind != 7) {
        state->flags = state->saved_flags;
        state->field_e6 = state->saved_e6;
        state->vec0_x = state->saved_vec_x;
        state->vec0_y = state->saved_vec_y;
        state->vec0_z = state->saved_vec_z;
        state->field_30 = state->saved_30;
        state->field_34 = state->saved_34;
        state->field_38 = state->saved_38;
        state->field_3c = state->saved_3c;
        state->field_58 = state->saved_58;
        state->field_5c = state->saved_5c;
        state->field_60 = state->saved_60;
        state->field_64 = state->saved_64;
        state->field_68 = state->saved_68;
        state->field_6c = state->saved_6c;
        state->field_70 = state->saved_70;
        state->field_74 = state->saved_74;
        state->field_78 = state->saved_78;
        rotation_turn_fixed_pair(state->field_94, state->field_a0, state->saved_a0);
        state->field_d4 = state->saved_d4;
        state->field_d8 = state->saved_d8;
        copy_100 = state->saved_100;
        state->field_100 = copy_100;
        state->field_104 = copy_100;
        state->field_d0 = state->saved_d0;
    } else {
        state->kind = 0;
    }

    /* Flag 4: cleared by camera_basis_to_rotation, set again here. */
    state->flags |= 4;
}
