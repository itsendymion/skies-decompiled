typedef signed char s8;
typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct BattleExtCharaDeferredDrawContext {
    u32 flags_00;
    u8 pad_04[0x08];
    f32 alpha_0C;
    u8 pad_10[0x18];
} BattleExtCharaDeferredDrawContext;

typedef struct BattleExtCharaDeferredDrawState {
    u8 pad_00[0x5C];
    void *field_5C;
    void *field_60;
    u8 pad_64[0x04];
    f32 scale_68;
    u8 pad_6C[0x08];
    u8 field_74[0x10];
    u8 field_84[0xD0];
    void *field_154;
} BattleExtCharaDeferredDrawState;

typedef struct BattleExtCharaDeferredDrawInner {
    void *owner_00;
    u8 pad_04[0x04];
    void *model_08;
    u8 pad_0C[0x10];
    f32 position_1C[3];
    void *rotation_28[3];
    f32 scale_34[3];
    u8 pad_40[0x0C];
    BattleExtCharaDeferredDrawState *state_4C;
} BattleExtCharaDeferredDrawInner;

typedef struct BattleExtCharaDeferredDrawObject {
    u8 pad_00[0x24];
    BattleExtCharaDeferredDrawInner *inner_24;
} BattleExtCharaDeferredDrawObject;

typedef struct BattleExtCharaDeferredDrawTask {
    BattleExtCharaDeferredDrawObject *object_00;
    s8 subtype_04;
    u8 mode_05;
    u8 pad_06[2];
    u32 flags_08;
    u8 pad_0C[4];
    f32 alpha_10;
    s32 value_14;
} BattleExtCharaDeferredDrawTask;

extern void render_texture_select_list(void *model);
extern void draw_context_init_default(BattleExtCharaDeferredDrawContext *context);
extern void battle_state_set_bit_800(void *unused, u32 *state);
extern void battle_ninja_tree_write_material_word_forward(void *owner, u32 color, s32 arg2, s32 arg3);
extern void material_set_blend_override(s32 value);
extern void render_matrix_push(void);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern s32 draw_context_push(BattleExtCharaDeferredDrawContext *context);
extern void render_matrix_translate(s32 arg0, f32 x, f32 y, f32 z);
extern void render_matrix_rotate_zyx(s32 arg0, void *x, void *y, void *z);
extern void render_matrix_scale(s32 arg0, f32 x, f32 y, f32 z);
extern s32 battle_two_pass_enabled(void);
extern void battle_two_pass_model_draw(void *owner, void *arg1, f32 scale);
extern void battle_model_dispatch_op3_scalar_alt(void *owner, void *arg1, void *arg2, f32 scale, s32 mode);
extern void battle_model_dispatch_op2_scalar(void *owner, void *arg1, f32 scale, s32 mode);
extern void battle_model_dispatch_op3_scalar(void *owner, void *arg1, void *arg2, f32 scale, s32 mode);
extern void battle_model_dispatch_animation(void *owner, void *arg1, f32 scale, s32 mode);
extern void battle_model_dispatch_op2_scalar_alt(void *owner, void *arg1, f32 scale, s32 mode);
extern void draw_context_pop(BattleExtCharaDeferredDrawContext *context);
extern void render_matrix_pop(void);

void battle_ext_chara_deferred_draw(BattleExtCharaDeferredDrawTask *task)
{
    BattleExtCharaDeferredDrawContext context;
    BattleExtCharaDeferredDrawInner *inner;
    BattleExtCharaDeferredDrawObject *object;
    BattleExtCharaDeferredDrawState *state;
    u8 mode;
    void *owner;
    f32 scale;
    u8 alpha;

    if (task->subtype_04 >= 0) {
        object = task->object_00;
        inner = object->inner_24;
        state = inner->state_4C;
        render_texture_select_list(inner->model_08);
        scale = state->scale_68;
        owner = object->inner_24->owner_00;
        draw_context_init_default(&context);
        if ((task->flags_08 & 0x8000) == 0) {
            battle_state_set_bit_800(state->field_154, (u32 *)&context);
            context.alpha_0C = task->alpha_10;
        } else {
            alpha = 0xFF - (s32)(255.0f * task->alpha_10);
            if (alpha >= 0xFF) {
                alpha = 0xFE;
            }
            battle_ninja_tree_write_material_word_forward(owner, 0xFFFFFF00 | alpha, -1, 0);
        }
        mode = task->mode_05;
        context.flags_00 |= 0x8000U;
        material_set_blend_override(task->value_14);
        render_matrix_push();
        light_bank1_to_view_space();
        light_bank2_to_view_space();
        if (draw_context_push(&context) != 0) {
            render_matrix_translate(0, inner->position_1C[0], inner->position_1C[1], inner->position_1C[2]);
            render_matrix_rotate_zyx(0, inner->rotation_28[0], inner->rotation_28[1], inner->rotation_28[2]);
            render_matrix_scale(0, inner->scale_34[0], inner->scale_34[1], inner->scale_34[2]);
            if (battle_two_pass_enabled() != 0) {
                battle_two_pass_model_draw(owner, state->field_5C, scale);
            } else {
                switch (task->subtype_04) {
                case 0:
                    battle_model_dispatch_op3_scalar_alt(owner, state->field_74, state->field_84, scale, mode);
                    break;
                case 1:
                    battle_model_dispatch_op2_scalar(owner, state->field_74, scale, mode);
                    break;
                case 2:
                    battle_model_dispatch_op3_scalar(owner, state->field_5C, state->field_60, scale, mode);
                    break;
                case 4:
                    battle_model_dispatch_animation(owner, state->field_5C, scale, mode);
                    break;
                case 3:
                    battle_model_dispatch_op2_scalar_alt(owner, state->field_5C, scale, mode);
                    break;
                }
            }
            draw_context_pop(&context);
        }
        render_matrix_pop();
    }
}
