typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Source {
    u32 texture;
    float u0, v0, u1, v1;
} Source;
typedef struct Model {
    u32 source;
    float x0, y0, x1, y1;
    u32 color;
    u8 rest[0x1c];
} Model;
typedef struct List {
    Source *sources;
    Model *models;
    u32 count;
    float unknownC, unknown10, x, y;
} List;
typedef struct Texture {
    u8 pad[12];
    void **data;
} Texture;
typedef struct Entry {
    u32 unknown[2];
    Texture *texture;
} Entry;
typedef struct Resource {
    Entry *entry;
} Resource;
typedef struct Vertex {
    float x, y, z, u, v;
    u32 color;
} Vertex;
extern Vertex sprite_vertices[4];
extern const float lbl_8034BDC4;
extern int route_transition_is_active(void);
extern void render_texture_select_list(Resource *);
extern void render_texture_bind_by_key(void *);
extern float screen_depth_map_range(float);
extern void packed_colour_scale_bytes(u32, u8 *, float, float);
extern void primitive_textured_strip_2d(Vertex *, u32, u32);
typedef struct State {
    u32 flags;
    int identifier;
    u32 value;
    float values[4];
    u32 blend_source, blend_dest, unknown;
} State;
extern void draw_context_init_default(State *);
extern int draw_context_push(const State *);
extern int draw_context_pop(State *);
extern void draw_context_reapply_full(void);
void sprite_group_draw_quads_state2(List *list, u32 state_flags, u32 mode, Resource *resource, u32 flags,
                 float unusedF1, float unusedF2, float z, float unusedF4, float rgb,
                 float alpha, float unusedF7) {
    State state;
    u8 bytes[4];
    u32 color, old;
    int i;
    Vertex *out;
    Source *source;
    Model *model;
    Texture *texture;
    float depth;
    if (route_transition_is_active() != 0)
        return;
    draw_context_init_default(&state);
    state.value |= state_flags;
    if (mode == 1) {
        state.blend_source = 8;
        state.blend_dest = 10;
    }
    draw_context_push(&state);
    texture = resource->entry->texture;
    render_texture_select_list(resource);
    render_texture_bind_by_key(*texture->data);
    out = sprite_vertices;
    for (i = 0; (u32)i < list->count; ++i) {
        depth = screen_depth_map_range(z + lbl_8034BDC4 * (float)i);
        model = &list->models[i];
        old = model->color;
        source = &list->sources[model->source];
        packed_colour_scale_bytes(old, bytes, rgb, alpha);
        color = ((u32)bytes[0] << 24) + ((u32)bytes[1] << 16) + ((u32)bytes[2] << 8) +
                bytes[3];
        model->color = color;
        out[0].x = list->x + model->x0;
        out[0].y = list->y + model->y0;
        out[0].z = depth;
        out[0].u = source->u0;
        out[0].v = source->v0;
        out[0].color = model->color;
        out[2].x = list->x + model->x1;
        out[2].y = out[0].y;
        out[2].z = depth;
        out[2].u = source->u1;
        out[2].v = out[0].v;
        out[2].color = out[0].color;
        out[3].x = out[2].x;
        out[3].y = list->y + model->y1;
        out[3].z = depth;
        out[3].u = out[2].u;
        out[3].v = source->v1;
        out[3].color = out[0].color;
        out[1].x = out[0].x;
        out[1].y = out[3].y;
        out[1].z = depth;
        out[1].u = out[0].u;
        out[1].v = out[3].v;
        out[1].color = out[0].color;
        primitive_textured_strip_2d(out, 4, flags);
        model->color = old;
    }
    draw_context_pop(0);
    draw_context_reapply_full();
}
