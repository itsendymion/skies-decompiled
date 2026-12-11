typedef float f32;
typedef signed int s32;

typedef struct ChunkCpuDrawModelPlainUnk {
    void* stream;
    void* entries;
    char pad8[0xc];
    f32 value;
} ChunkCpuDrawModelPlainUnk;

extern s32 draw_pass;
extern s32 chunk_draw_layer;
extern s32 chunk_plain_vertex_type;
extern s32 chunk_draw_flags;
extern void* transformed_vertices;
extern f32 lbl_8034CF3C;

extern s32 cull_test_bounding_sphere(ChunkCpuDrawModelPlainUnk* arg0);
extern s32 chunk_cpu_transform_vertices_plain(void* stream, void* base);
extern void chunk_cpu_walk_strips_plain(void* entries, s32 value, void* base);
extern void view_load_projection_lit_no_model(void);

s32 chunk_cpu_draw_model_plain(ChunkCpuDrawModelPlainUnk* arg0) {
    void* entries;
    void* base;

    if ((chunk_draw_flags & 0x100) && (arg0->value > lbl_8034CF3C)) {
        if (cull_test_bounding_sphere(arg0) != 0) {
            return -1;
        }
    }

    base = transformed_vertices;
    if (arg0->stream != 0) {
        chunk_plain_vertex_type = chunk_cpu_transform_vertices_plain(arg0->stream, base);
    }

    entries = arg0->entries;
    if (entries != 0) {
        view_load_projection_lit_no_model();
        switch (draw_pass) {
        case 1:
            chunk_draw_layer = 0;
            chunk_cpu_walk_strips_plain(entries, chunk_plain_vertex_type, base);
            break;
        case 2:
            chunk_draw_layer = 1;
            chunk_cpu_walk_strips_plain(entries, chunk_plain_vertex_type, base);
            break;
        case 3:
            chunk_draw_layer = 2;
            chunk_cpu_walk_strips_plain(entries, chunk_plain_vertex_type, base);
            break;
        case 4:
            chunk_draw_layer = 3;
            chunk_cpu_walk_strips_plain(entries, chunk_plain_vertex_type, base);
            chunk_draw_layer = 4;
            chunk_cpu_walk_strips_plain(entries, chunk_plain_vertex_type, base);
            break;
        case 5:
            chunk_draw_layer = 3;
            chunk_cpu_walk_strips_plain(entries, chunk_plain_vertex_type, base);
            break;
        case 6:
            chunk_draw_layer = 4;
            chunk_cpu_walk_strips_plain(entries, chunk_plain_vertex_type, base);
            break;
        }
    }

    return 0;
}
