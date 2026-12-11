typedef signed int s32;
typedef unsigned int u32;

typedef struct DrawContextResetStacksVector {
    float x;
    float y;
    float z;
    float w;
} DrawContextResetStacksVector;

typedef struct DrawContextResetStacksRecord {
    u32 flags_00;
    s32 identifier_04;
    u32 value_08;
    DrawContextResetStacksVector vector_0C;
    u32 value_1C;
    u32 value_20;
    s32 value_24;
} DrawContextResetStacksRecord;

extern DrawContextResetStacksRecord draw_context_current;
extern DrawContextResetStacksRecord draw_context_stack[];
extern s32 clip_planes_depth;
extern s32 draw_context_depth;
extern s32 field_fog_enabled;

extern void draw_context_fill_defaults(s32 mode, DrawContextResetStacksRecord *record);
extern void chunk_cpu_set_control_flags(s32 value);
extern void chunk_cpu_set_forced_strip_flags(s32 first, s32 second);
extern void render_set_blend_side(s32 index, s32 value);
extern void chunk_cpu_set_four_values(DrawContextResetStacksVector *value);
extern void fade_layer_apply_fog(void);
extern void fog_turn_off_twin(void);
extern void words_copy_block(void *destination, const void *source, u32 length);

void draw_context_reset_stacks(void) {
    clip_planes_depth = 0;
    draw_context_depth = 0;
    draw_context_fill_defaults(0, draw_context_stack);
    chunk_cpu_set_control_flags(draw_context_stack[0].flags_00);
    chunk_cpu_set_forced_strip_flags(draw_context_stack[0].identifier_04, draw_context_stack[0].value_08);
    render_set_blend_side(0, draw_context_stack[0].value_1C);
    render_set_blend_side(1, draw_context_stack[0].value_20);
    chunk_cpu_set_four_values(&draw_context_stack[0].vector_0C);
    if (draw_context_stack[0].value_24 == 1 && field_fog_enabled == 1) {
        fade_layer_apply_fog();
    } else {
        fog_turn_off_twin();
    }
    words_copy_block(&draw_context_current, draw_context_stack, 0x28);
}
