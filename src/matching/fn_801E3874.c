typedef float f32;
typedef int s32;
typedef unsigned int u32;
typedef unsigned short u16;

typedef struct ActorModelDrawVec3f {
    f32 x;
    f32 y;
    f32 z;
} ActorModelDrawVec3f;

typedef struct ActorModelDrawDescriptor {
    u32 display_list;
    char pad_04[6];
    u16 flags_0A;
} ActorModelDrawDescriptor;

typedef struct ActorModelDrawState {
    char pad_000[0xE4];
    char *display_root_E4;
    ActorModelDrawDescriptor *descriptor_E8;
    char pad_0EC[0xA0];
    f32 scale_18C;
} ActorModelDrawState;

extern s32 model_walk_node_index;
extern s32 anim_interpolator_index;
extern s32 anim_node_cursor_kind;
extern u32 anim_kind4_node_cursor;
extern u32 anim_kind3_node_cursor;
extern u32 anim_kind2_node_cursor;
extern u32 anim_kind1_node_cursor;

extern void model_anim_begin_descriptor(ActorModelDrawDescriptor *descriptor, f32 scale);
extern void model_walk_node_tree(void *display_root, ActorModelDrawDescriptor *descriptor,
                       f32 scale, ActorModelDrawVec3f *out);
extern void render_matrix_push(void);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern void render_matrix_set_identity(s32 matrix);
extern void render_matrix_rotate_y(s32 matrix, void *display_list);
extern void render_matrix_pop(void);

void actor_model_draw(ActorModelDrawState *state, ActorModelDrawVec3f *out, s32 flag) {
    void *display_root;
    ActorModelDrawVec3f position;

    display_root = state->display_root_E4 + 8;
    if (state->descriptor_E8 != 0) {
        anim_node_cursor_kind = state->descriptor_E8->flags_0A & 0xF;
        anim_interpolator_index = (s32)state->descriptor_E8->flags_0A >> 6;

        switch (anim_node_cursor_kind) {
        case 1:
            anim_kind1_node_cursor = state->descriptor_E8->display_list;
            break;
        case 2:
            anim_kind2_node_cursor = state->descriptor_E8->display_list;
            break;
        case 3:
            anim_kind3_node_cursor = state->descriptor_E8->display_list;
            break;
        case 4:
            anim_kind4_node_cursor = state->descriptor_E8->display_list;
            break;
        }

        model_anim_begin_descriptor(state->descriptor_E8, state->scale_18C);
    }

    model_walk_node_index = 0;
    render_matrix_push();
    light_bank1_to_view_space();
    light_bank2_to_view_space();
    render_matrix_set_identity(0);
    render_matrix_rotate_y(0, (void *)flag);
    model_walk_node_tree(display_root, state->descriptor_E8, state->scale_18C, &position);
    render_matrix_pop();

    out->x = position.x;
    out->y = position.y;
    out->z = position.z;
}
