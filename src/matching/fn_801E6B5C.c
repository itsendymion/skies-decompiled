typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct ActorDrawNodeTreeState {
    char pad_000[0x1C];
    f32 field_01C;
    char pad_020[0x18];
    f32 position_038[3];
    s32 rotation_044[3];
    f32 scale_050[3];
    char pad_05C[0x88];
    u32 handle_0E4;
    char pad_0E8[0x18];
    void *resource_100;
    char pad_104[0x72];
    u16 field_176;
    char pad_178[0x0C];
    s32 field_184;
} ActorDrawNodeTreeState;

extern f32 lbl_8034C000;

extern void render_texture_select_list(void *resource);
extern void render_matrix_push(void);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern void route_object_push_draw_context(ActorDrawNodeTreeState *state);
extern void render_matrix_translate(s32 matrix, f32 x, f32 y, f32 z);
extern void render_matrix_rotate_zyx(s32 matrix, s32 x, s32 y, s32 z);
extern void render_matrix_scale(s32 matrix, f32 x, f32 y, f32 z);
extern void ninja_tree_draw_staged(s32 x, s32 y, s32 z, u16 field, u32 handle);
extern void draw_context_pop(s32 arg0);
extern void render_matrix_pop(void);

void actor_draw_node_tree(ActorDrawNodeTreeState *state) {
    if (state->handle_0E4 == 0) {
        return;
    }
    if (state->field_01C <= lbl_8034C000) {
        return;
    }
    switch (state->field_184) {
    case 0:
        break;
    default:
        return;
    }

    if (state->resource_100 != 0) {
        render_texture_select_list(state->resource_100);
    }
    render_matrix_push();
    light_bank1_to_view_space();
    light_bank2_to_view_space();
    route_object_push_draw_context(state);
    render_matrix_translate(0, state->position_038[0], state->position_038[1],
                state->position_038[2]);
    render_matrix_rotate_zyx(0, state->rotation_044[0], state->rotation_044[1],
                state->rotation_044[2]);
    render_matrix_scale(0, state->scale_050[0], state->scale_050[1],
                state->scale_050[2]);
    ninja_tree_draw_staged(state->rotation_044[0], state->rotation_044[1],
                state->rotation_044[2], state->field_176,
                state->handle_0E4 + 8);
    draw_context_pop(0);
    render_matrix_pop();
}
