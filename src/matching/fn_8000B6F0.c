typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct RenderCommand {
    void *object_00;
    char pad_04[0x18];
    f32 position_1C[3];
    u32 rotation_28[3];
    f32 scale_34[3];
    char pad_40[4];
    u8 mode_44;
} RenderCommand;

extern void render_matrix_push(void);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern void render_matrix_translate(int matrix, f32 x, f32 y, f32 z);
extern void render_matrix_rotate_zyx(int matrix, u32 x, u32 y, u32 z);
extern void render_matrix_scale(int matrix, f32 x, f32 y, f32 z);
extern void battle_model_dispatch_op1(void *object, int mode);
extern void render_matrix_pop(void);

void battle_stage_object_draw(RenderCommand *command) {
    if (command->object_00 != 0) {
        render_matrix_push();
        light_bank1_to_view_space();
        light_bank2_to_view_space();
        render_matrix_translate(0, command->position_1C[0], command->position_1C[1], command->position_1C[2]);
        render_matrix_rotate_zyx(0, command->rotation_28[0], command->rotation_28[1], command->rotation_28[2]);
        render_matrix_scale(0, command->scale_34[0], command->scale_34[1], command->scale_34[2]);
        battle_model_dispatch_op1(command->object_00, command->mode_44);
        render_matrix_pop();
    }
}
