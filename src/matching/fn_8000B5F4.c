typedef float f32;
typedef int s32;
typedef short s16;
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct ResourceHolder {
    char pad_00[8];
    void *root;
} ResourceHolder;

typedef struct RenderCommand {
    void *object;
    char pad_04[8];
    void *auxiliary;
    ResourceHolder *resource;
    char pad_14[2];
    s16 record_index;
    char pad_18[4];
    Vec3f position;
    u32 rotation[3];
    Vec3f scale;
    char pad_40[4];
    u8 mode;
} RenderCommand;

extern void render_matrix_push(void);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern void render_matrix_translate(s32 arg0, f32 x, f32 y, f32 z);
extern void render_matrix_rotate_zyx(s32 arg0, u32 x, u32 y, u32 z);
extern void render_matrix_scale(s32 arg0, f32 x, f32 y, f32 z);
extern s32 battle_model_record_read_chunk_value(void *root, void **out, u32 value_index, s32 record_index);
extern void battle_model_dispatch_op3_scalar(void *object, void *auxiliary, void *selected, f32 value, s32 mode);
extern void battle_model_dispatch_op2_scalar_alt(void *object, void *auxiliary, f32 value, s32 mode);
extern void battle_model_dispatch_op1(void *object, s32 mode);
extern void render_matrix_pop(void);

void battle_stage_object_draw_animated(RenderCommand *command, f32 value) {
    void *selected = 0;

    render_matrix_push();
    light_bank1_to_view_space();
    light_bank2_to_view_space();
    render_matrix_translate(0, command->position.x, command->position.y, command->position.z);
    render_matrix_rotate_zyx(0, command->rotation[0], command->rotation[1], command->rotation[2]);
    render_matrix_scale(0, command->scale.x, command->scale.y, command->scale.z);

    battle_model_record_read_chunk_value(command->resource->root, &selected, 1, command->record_index);

    if (command->object != 0) {
        if (command->auxiliary != 0 && selected != 0) {
            battle_model_dispatch_op3_scalar(command->object, command->auxiliary, selected, value, command->mode);
        } else if (command->auxiliary != 0) {
            battle_model_dispatch_op2_scalar_alt(command->object, command->auxiliary, value, command->mode);
        } else {
            battle_model_dispatch_op1(command->object, command->mode);
        }
    }

    render_matrix_pop();
}
