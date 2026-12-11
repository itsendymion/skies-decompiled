typedef unsigned char u8;
typedef unsigned int u32;

typedef struct VertexSetRunSecondProjectionState {
    u8 pad_00[4];
    u8 field_04[0x28];
    u8 field_2C[0x1C];
    u32 field_48;
    u32 field_4C;
} VertexSetRunSecondProjectionState;

extern void render_matrix_push(void);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern void render_matrix_set_identity(int matrix);
extern void vertex_set_second_projection_walk(void *field_04, u32 field_48, u32 field_4C,
                        void *field_2C);
extern void render_matrix_pop(void);

void vertex_set_run_second_projection(VertexSetRunSecondProjectionState *state)
{
    render_matrix_push();
    light_bank1_to_view_space();
    light_bank2_to_view_space();
    render_matrix_set_identity(0);
    vertex_set_second_projection_walk(state->field_04, state->field_48, state->field_4C,
                state->field_2C);
    render_matrix_pop();
}
