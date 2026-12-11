typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct BattleModelObjectDrawState {
    s16 record_index_00;
    f32 frame_04;
} BattleModelObjectDrawState;

extern f32 float_store_zero_return_one(f32 *value, f32 x, f32 z);
extern void battle_model_dispatch_op1(void *object, s32 mode);
extern void battle_model_dispatch_op2_scalar_alt(void *object, void *selected, f32 frame, s32 mode);
extern s32 battle_model_record_read_chunk_value(void *root, void **out, u32 value_index, s32 record_index);
extern void arena_free_list0_clone(void *resource);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern void render_matrix_rotate_zyx(s32 matrix, s32 x, s32 y, s32 z);
extern void render_matrix_scale(s32 matrix, f32 x, f32 y, f32 z);
extern void render_matrix_translate(s32 matrix, f32 x, f32 y, f32 z);
extern void render_matrix_pop(void);
extern void render_matrix_push(void);
extern s32 render_texture_select_list(void *resource);

void battle_model_object_draw(void *object)
{
    u8 *object_bytes = (u8 *)object;
    u8 *command = *(u8 **)(object_bytes + 0x24);
    BattleModelObjectDrawState *state = *(BattleModelObjectDrawState **)(command + 0x4C);

    switch (object_bytes[0x19]) {
    case 0:
        object_bytes[0x19] = 1;
        break;
    case 1:
    {
        u8 *selected;
        s32 angle_x;
        s32 angle_y;
        s32 angle_z;

        render_texture_select_list(*(void **)(command + 0x08));
        render_matrix_push();
        light_bank1_to_view_space();
        light_bank2_to_view_space();
        render_matrix_translate(0, *(f32 *)(command + 0x1C),
                    *(f32 *)(command + 0x20), *(f32 *)(command + 0x24));
        angle_x = (s32)(182.04445f * (f32)*(s32 *)(command + 0x28));
        angle_y = (s32)(182.04445f * (f32)*(s32 *)(command + 0x2C));
        angle_z = (s32)(182.04445f * (f32)*(s32 *)(command + 0x30));
        render_matrix_rotate_zyx(0, angle_x, angle_y, angle_z);
        render_matrix_scale(0, *(f32 *)(command + 0x34),
                    *(f32 *)(command + 0x38), *(f32 *)(command + 0x3C));
        if (battle_model_record_read_chunk_value(
                *(void **)(*(u8 **)(command + 0x10) + 0x08),
                (void **)&selected, state->record_index_00,
                *(s16 *)(command + 0x16)) != 0) {
            battle_model_dispatch_op2_scalar_alt(*(void **)command, selected, state->frame_04,
                        *(u8 *)(command + 0x44));
        } else {
            battle_model_dispatch_op1(*(void **)command, *(u8 *)(command + 0x44));
        }
        float_store_zero_return_one((f32 *)(command + 0x20), *(f32 *)(command + 0x1C),
                    *(f32 *)(command + 0x24));
        render_matrix_pop();
        if (state != 0) {
            state->frame_04 += 1.0f;
            if (state->frame_04 >= (f32)*(u32 *)(selected + 0x04)) {
                state->frame_04 = 0.0f;
            }
        }
        break;
    }
    case 2:
        arena_free_list0_clone(state);
        object_bytes[0x18] |= 0x40;
        break;
    default:
        break;
    }
}
