typedef struct ModelDrawPosedLitArgs {
    void *field_00;
    void *field_04;
    float field_08;
    float field_0C;
    float field_10;
    int field_14;
    int field_18;
    int field_1C;
    float field_20;
    float field_24;
    float field_28;
} ModelDrawPosedLitArgs;

extern void render_texture_select_list(void *value);
extern void render_matrix_push(void);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern void render_matrix_translate(int index, float x, float y, float z);
extern void render_matrix_rotate_zyx(int index, int x, int y, int z);
extern void render_matrix_scale(int index, float x, float y, float z);
extern void chunk_cpu_draw_tree_lit_bank1(void *value);
extern void render_matrix_pop(void);

void model_draw_posed_lit(ModelDrawPosedLitArgs *args)
{
    render_texture_select_list(args->field_00);
    render_matrix_push();
    light_bank1_to_view_space();
    light_bank2_to_view_space();
    render_matrix_translate(0, args->field_08, args->field_0C, args->field_10);
    render_matrix_rotate_zyx(0, args->field_14, args->field_18, args->field_1C);
    render_matrix_scale(0, args->field_20, args->field_24, args->field_28);
    chunk_cpu_draw_tree_lit_bank1(args->field_04);
    render_matrix_pop();
}
