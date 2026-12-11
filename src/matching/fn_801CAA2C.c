typedef signed int s32;
typedef unsigned int u32;

typedef struct DrawContextReapplyFullVector {
    float x;
    float y;
    float z;
    float w;
} DrawContextReapplyFullVector;

typedef struct DrawContextReapplyFullState {
    s32 field_00;
    s32 field_04;
    s32 field_08;
    DrawContextReapplyFullVector vector_0C;
    s32 field_1C;
    s32 field_20;
    s32 state_24;
} DrawContextReapplyFullState;

extern DrawContextReapplyFullState draw_context_current;
extern s32 field_fog_enabled;
extern u32 chunk_draw_flags;
extern u32 forced_strip_keep_mask;
extern u32 forced_strip_set_mask;

extern void chunk_cpu_set_control_flags(s32 value);
extern void chunk_cpu_set_forced_strip_flags(s32 first, s32 second);
extern void render_set_blend_side(s32 index, s32 value);
extern void chunk_cpu_set_four_values(DrawContextReapplyFullVector *value);
extern void fade_layer_apply_fog(void);
extern void fog_turn_off_twin(void);
extern s32 words_blocks_equal(const void *first, const void *second, u32 size);

void draw_context_reapply_full(void)
{
    chunk_cpu_set_control_flags(draw_context_current.field_00);
    chunk_cpu_set_forced_strip_flags(draw_context_current.field_04, draw_context_current.field_08);
    render_set_blend_side(0, draw_context_current.field_1C);
    render_set_blend_side(1, draw_context_current.field_20);
    chunk_cpu_set_four_values(&draw_context_current.vector_0C);
    if (draw_context_current.state_24 == 1 && field_fog_enabled == 1) {
        fade_layer_apply_fog();
    } else {
        fog_turn_off_twin();
    }
}

void draw_context_apply(DrawContextReapplyFullState *state)
{
    if ((u32)state->field_00 != chunk_draw_flags) {
        chunk_cpu_set_control_flags(state->field_00);
    }
    if ((u32)state->field_04 != forced_strip_keep_mask ||
        (u32)state->field_08 != forced_strip_set_mask) {
        chunk_cpu_set_forced_strip_flags(state->field_04, state->field_08);
    }
    render_set_blend_side(0, state->field_1C);
    render_set_blend_side(1, state->field_20);
    if (words_blocks_equal(&state->vector_0C, &draw_context_current.vector_0C,
                    sizeof(DrawContextReapplyFullVector)) != 1) {
        draw_context_current.vector_0C = state->vector_0C;
        chunk_cpu_set_four_values(&state->vector_0C);
    }
    if (state->state_24 != 0 && field_fog_enabled != 0) {
        fade_layer_apply_fog();
        draw_context_current.state_24 = 1;
    } else {
        fog_turn_off_twin();
        draw_context_current.state_24 = 0;
    }
}
