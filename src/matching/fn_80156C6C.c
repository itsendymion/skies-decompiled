typedef unsigned char u8;

typedef struct Fn80156C6CTransform {
    u8 pad_00[0x38];
    float position_38[3];
    int rotation_44[3];
} Fn80156C6CTransform;

extern void render_matrix_translate(void *context, float x, float y, float z);
extern void render_matrix_rotate_yxz(void *context, int x, int y, int z);

void ship_context_apply_position_rotation(void *context, Fn80156C6CTransform *transform) {
    render_matrix_translate(
        context,
        transform->position_38[0],
        transform->position_38[1],
        transform->position_38[2]
    );
    render_matrix_rotate_yxz(
        context,
        transform->rotation_44[0],
        transform->rotation_44[1],
        transform->rotation_44[2]
    );
}
