typedef signed int s32;
typedef unsigned short u16;
typedef unsigned char u8;

#define FN_80156DA0_POINTER(base, offset) \
    (*(void **)((u8 *)(base) + (offset)))
#define FN_80156DA0_FLOAT(base, offset) \
    (*(float *)((u8 *)(base) + (offset)))
#define FN_80156DA0_WORD(base, offset) \
    (*(s32 *)((u8 *)(base) + (offset)))
#define FN_80156DA0_HALF(base, offset) \
    (*(u16 *)((u8 *)(base) + (offset)))

extern const float lbl_8034A900;

extern void render_texture_select_list(void *resource);
extern void render_matrix_push(void);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern void render_setup_empty_stub(void *context_data);
extern void route_object_push_draw_context(void *context);
extern void render_matrix_multiply(int destination, void *source);
extern void model_draw_with_staged_command(u16 identifier, void *resource);
extern void draw_context_pop(int destination);
extern void render_matrix_pop(void);

void ship_actor_draw_static(void *context, void *nested)
{
    void *resource = FN_80156DA0_POINTER(context, 0xE4);

    if (resource != 0) {
        if (FN_80156DA0_FLOAT(context, 0x1C) <= lbl_8034A900) {
            return;
        }

        switch (FN_80156DA0_WORD(context, 0x184)) {
        case 0: {
            void *value = FN_80156DA0_POINTER(context, 0x100);

            if (value != 0) {
                render_texture_select_list(value);
            }
            render_matrix_push();
            light_bank1_to_view_space();
            light_bank2_to_view_space();
            render_setup_empty_stub((u8 *)context + 0x38);
            route_object_push_draw_context(context);
            render_matrix_multiply(0, nested);
            model_draw_with_staged_command(FN_80156DA0_HALF(context, 0x176),
                        FN_80156DA0_POINTER(context, 0xE4));
            draw_context_pop(0);
            render_matrix_pop();
            break;
        }
        default:
            break;
        }
    }
}
