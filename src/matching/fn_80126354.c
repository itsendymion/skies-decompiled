typedef unsigned char u8;

extern void render_matrix_set_identity(void *context);
extern void ship_context_apply_position_rotation(void *context, void *transform);
extern void ship_actor_sample_animation_into(void *object, void *transform);
extern void ship_owner_bind_matrices(int index, void *first, void *second);

void ship_selector_pose_models(void *object, void *context) {
    u8 first[0x270];
    u8 second[0x270];
    u8 *context_bytes = context;
    u8 *object_bytes = object;

    render_matrix_set_identity(context_bytes + 0x40);
    ship_context_apply_position_rotation(context_bytes + 0x40, object);
    if (*(void **)(object_bytes + 0xE8) != 0) {
        ship_actor_sample_animation_into(object, first);
        ship_context_apply_position_rotation(context_bytes + 0x40, first);
    }

    render_matrix_set_identity(context_bytes);
    ship_context_apply_position_rotation(context_bytes, object);
    if (*(void **)(object_bytes + 0xE8) != 0) {
        ship_actor_sample_animation_into(object, second);
        ship_context_apply_position_rotation(context_bytes, second);
    }

    ship_owner_bind_matrices(1, context, context_bytes + 0x40);
}
