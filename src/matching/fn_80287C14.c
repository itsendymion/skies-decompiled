typedef float f32;
typedef signed int s32;
typedef unsigned char u8;

typedef struct EffectStreamState EffectStreamState;

static inline void* Stream(EffectStreamState* state)
{
    return *(void**)((u8*)state + 0x0);
}

static inline void* Entries(EffectStreamState* state)
{
    return *(void**)((u8*)state + 0x4);
}

static inline f32 Value(EffectStreamState* state)
{
    return *(f32*)((u8*)state + 0x14);
}

extern s32 draw_pass;
extern s32 transformed_vertex_kind;
extern s32 chunk_draw_layer;
extern s32 chunk_draw_flags;
extern void* transformed_vertices;
extern f32 lbl_8034CF1C;

extern s32 cull_test_bounding_sphere(EffectStreamState* state);
extern s32 chunk_cpu_transform_vertices_effect(void* stream, void* base);
extern void chunk_cpu_walk_strips_effect(void* entries, s32 value, void* base);
extern void view_load_projection_lit_no_model(void);

s32 chunk_cpu_draw_model_effect(EffectStreamState* state)
{
    void* entries;
    void* base;

    if ((chunk_draw_flags & 0x100) && (Value(state) > lbl_8034CF1C)) {
        if (cull_test_bounding_sphere(state) != 0) {
            return -1;
        }
    }

    base = transformed_vertices;
    if (Stream(state) != 0) {
        transformed_vertex_kind = chunk_cpu_transform_vertices_effect(Stream(state), base);
    }

    entries = Entries(state);
    if (entries != 0) {
        view_load_projection_lit_no_model();
        switch (draw_pass) {
        case 1:
            chunk_draw_layer = 0;
            chunk_cpu_walk_strips_effect(entries, transformed_vertex_kind, base);
            break;
        case 2:
            chunk_draw_layer = 1;
            chunk_cpu_walk_strips_effect(entries, transformed_vertex_kind, base);
            break;
        case 3:
            chunk_draw_layer = 2;
            chunk_cpu_walk_strips_effect(entries, transformed_vertex_kind, base);
            break;
        case 4:
            chunk_draw_layer = 3;
            chunk_cpu_walk_strips_effect(entries, transformed_vertex_kind, base);
            chunk_draw_layer = 4;
            chunk_cpu_walk_strips_effect(entries, transformed_vertex_kind, base);
            break;
        case 5:
            chunk_draw_layer = 3;
            chunk_cpu_walk_strips_effect(entries, transformed_vertex_kind, base);
            break;
        case 6:
            chunk_draw_layer = 4;
            chunk_cpu_walk_strips_effect(entries, transformed_vertex_kind, base);
            break;
        }
    }
}
