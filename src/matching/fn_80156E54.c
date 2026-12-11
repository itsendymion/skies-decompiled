typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef float f32;

typedef struct ShipActorDrawAnimatedFloatState {
    u8 pad_00[4];
    u32 count_04;
} ShipActorDrawAnimatedFloatState;

typedef struct ShipActorDrawAnimatedContext {
    u8 pad_000[0x1C];
    f32 threshold_01C;
    u8 pad_020[0xE4 - 0x20];
    void *resource_0E4;
    ShipActorDrawAnimatedFloatState *float_state_0E8;
    void *value_0EC;
    u8 pad_0F0[0x100 - 0xF0];
    void *value_100;
    u8 pad_104[0x176 - 0x104];
    u16 id_176;
    u8 pad_178[0x184 - 0x178];
    s32 mode_184;
    u8 pad_188[0x18C - 0x188];
    f32 frame_18C;
    f32 step_190;
    u8 pad_194[4];
    s32 wrapped_198;
} ShipActorDrawAnimatedContext;

extern const f32 lbl_8034A8F8;
extern const f32 lbl_8034A900;
extern const f32 lbl_8034A904;

extern void render_texture_select_list(void *value);
extern void render_matrix_push(void);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern void render_setup_empty_stub(void *value);
extern void route_object_push_draw_context(void *context);
extern void render_matrix_multiply(int destination, void *source);
extern void model_draw_with_motions(u16 kind, void *resource, void *value0,
                        void *value1, f32 amount);
extern void model_draw_with_staged_command(u16 kind, void *resource);
extern void draw_context_pop(int destination);
extern void render_matrix_pop(void);

void ship_actor_draw_animated(ShipActorDrawAnimatedContext *context, void *nested)
{
    u32 local[2];
    void *value;
    u32 second;

    value = context->value_100;
    if (value != 0) {
        second = *(u32 *)((u8 *)value + 4);
    } else {
        second = 0;
    }

    if (context->resource_0E4 != 0) {
        if (context->mode_184 != 0 ||
            lbl_8034A900 >= context->threshold_01C) {
            if (context->float_state_0E8 != 0) {
                context->frame_18C += context->step_190;
                if (lbl_8034A8F8 > context->step_190) {
                    if (lbl_8034A8F8 > context->frame_18C) {
                        context->wrapped_198 = 1;
                        context->frame_18C =
                            (f32)context->float_state_0E8->count_04 - lbl_8034A904;
                        return;
                    }
                } else if (context->frame_18C >
                           (f32)context->float_state_0E8->count_04 - lbl_8034A904) {
                    context->wrapped_198 = 1;
                    context->frame_18C = lbl_8034A8F8;
                }
            } else {
                context->wrapped_198 = 1;
            }
            return;
        }
        if (value != 0) {
            local[1] = second;
            local[0] = *(u32 *)context->value_100;
            render_texture_select_list(local);
        }
        render_matrix_push();
        light_bank1_to_view_space();
        light_bank2_to_view_space();
        render_setup_empty_stub((u8 *)context + 0x38);
        route_object_push_draw_context(context);
        render_matrix_multiply(0, nested);
        if (context->float_state_0E8 != 0) {
            model_draw_with_motions(context->id_176, context->resource_0E4,
                        context->float_state_0E8, context->value_0EC,
                        context->frame_18C);
            context->frame_18C += context->step_190;
            if (lbl_8034A8F8 > context->step_190) {
                if (lbl_8034A8F8 > context->frame_18C) {
                    context->wrapped_198 = 1;
                    context->frame_18C =
                        (f32)context->float_state_0E8->count_04 - lbl_8034A904;
                }
            } else if (context->frame_18C >
                       (f32)context->float_state_0E8->count_04 - lbl_8034A904) {
                context->wrapped_198 = 1;
                context->frame_18C = lbl_8034A8F8;
            }
        } else {
            model_draw_with_staged_command(context->id_176, context->resource_0E4);
            context->wrapped_198 = 1;
        }
        draw_context_pop(0);
        render_matrix_pop();
    }
}
