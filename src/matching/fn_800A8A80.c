typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;
typedef struct Task Task;
typedef struct Owner Owner;
typedef struct Storage Storage;
typedef struct Input Input;
typedef struct Mid Mid;
typedef struct Resource Resource;
struct Resource {
    u8 *data;
    void *payload;
};
struct Input {
    u8 gap_0[36];
    u32 mode24;
    u32 mode28;
    u32 mode2c;
    u32 mode30;
    u8 gap_34[20];
    u32 limit;
    u8 gap_4C[60];
    f32 scale[3];
    u8 gap_94[24];
    u32 width;
    u32 height;
};
struct Mid {
    u8 gap_0[16];
    Input *input;
};
struct Task {
    u8 gap_0[8];
    Task *parent;
    u8 gap_C[12];
    u8 flags;
    u8 state;
    u8 gap_1A[1];
    u8 type;
    u8 gap_1C[8];
    Owner *owner;
};
struct Storage {
    Task *source;
    u8 gap_4[4];
    Resource *resource;
    s32 count;
    void *table;
    u32 frame;
    u8 gap_18[4];
    s32 index;
    f32 scale[2];
};
struct Owner {
    u8 gap_0[28];
    f32 alpha;
    u8 gap_20[12];
    u32 context_value;
    u32 blend[2];
    f32 position[3];
    s32 rotation[3];
    f32 scale[3];
    u8 gap_5C[136];
    void *object;
    u8 gap_E8[24];
    Resource *resource;
    u8 gap_104[114];
    u16 mode;
    u8 gap_178[80];
    Mid *mid;
    u8 gap_1CC[12];
    u8 *payload;
    u8 gap_1DC[48];
    s32 rotation2[3];
    u8 gap_218[26];
    u16 count;
    u8 gap_234[40];
    void *aux;
    Storage *storage;
    void *children;
};
typedef struct Render {
    f32 x, y;
    u16 index;
    u8 gapA[2];
    u32 a, b;
    u8 alpha;
    u8 gap15[3];
    u16 width, height;
    Resource *resource;
} Render;
extern Resource *object_texture_list(Owner *);
extern void texture_cache_register_list(Resource *);
extern void geometry_effect_place_particle(Owner *, Storage *);
extern void *arena_allocate_counted_list0(s32, u32);
extern void *pair_table_first_word(void *, s32, s32);
extern void draw_context_init_default(void *);
extern s32 draw_context_push(void *);
extern void draw_context_pop(s32);
extern void effect_sprite_draw_facing(Render *, void *, s32, void *, s32, s32);
extern void arena_free_list0(void *);
extern void render_matrix_set_identity(void *);
extern void camera_angles_copy_masked(void *, void *, u32);
extern void render_matrix_rotate_yxz(void *, s32, s32, s32);
extern void matrix_rotation_angles_zyx(void *, s32 *);
extern void render_texture_select_list(Resource *);
extern void render_texture_bind_current_list(void *);
extern void render_matrix_rotate_zyx(void *, s32, s32, s32);
extern void route_object_draw_animated_model(Owner *, void *, void *);
extern void texture_cache_release_list(Resource *, s32);
extern void effect_task_clear_callback(Task *);
static inline Input *input(Storage *s)
{
    return s->source->owner->mid->input;
}
static inline s32 unavailable(Owner *o)
{
    return o->payload ? *(s32 *)(o->payload + 0x1A0) : 1;
}
static inline void attach(Owner *o, Storage *s)
{
    if (s->resource)
        o->resource = s->resource;
    else {
        o->resource = object_texture_list(o);
        s->resource = o->resource;
    }
    if (o->resource)
        texture_cache_register_list(o->resource);
}
static inline void place(Owner *o, Storage *s, f32 *matrix)
{
    s32 angle;
    s32 z;
    s32 y;
    s32 x;
    if (input(s)->mode30 == 1) {
        render_matrix_set_identity(matrix);
        angle = o->rotation[2];
        camera_angles_copy_masked(o->position, o->rotation, 3);
        o->rotation[2] = angle;
        render_matrix_rotate_yxz(matrix, o->rotation[0], o->rotation[1], o->rotation[2]);
        matrix_rotation_angles_zyx(matrix, o->rotation);
    }
    if (o->resource) {
        render_texture_select_list(o->resource);
        if (s->table)
            render_texture_bind_current_list(pair_table_first_word(s->table, s->index, s->count));
        else
            render_texture_bind_current_list(0);
    }
    x = o->rotation[0];
    y = o->rotation[1];
    z = o->rotation[2];
    render_matrix_set_identity(matrix);
    if (input(s)->mode30 == 0)
        render_matrix_rotate_zyx(matrix, s->source->owner->rotation2[0], s->source->owner->rotation2[1],
                    s->source->owner->rotation2[2]);
    render_matrix_rotate_zyx(matrix, o->rotation[0], o->rotation[1], o->rotation[2]);
    matrix_rotation_angles_zyx(matrix, o->rotation);
    if (!unavailable(s->source->owner)) {
        if (s->table) {
            void *v = pair_table_first_word(s->table, s->index, s->count);
            route_object_draw_animated_model(o, v, o->resource->payload);
        } else
            route_object_draw_animated_model(o, 0, o->resource->payload);
    }
    o->rotation[0] = x;
    o->rotation[1] = y;
    o->rotation[2] = z;
}
void geometry_particle_child_task(Task *self)
{
    Owner *o = self->owner;
    Storage *s = o->storage;
    if (self->parent->flags & 0x40)
        self->state = 255;
    if (self->flags & 0x20)
        self->state = 255;
    switch ((s32)self->state) {
    case 0:
        self->type = 251;
        if (s->resource)
            attach(o, s);
        o->scale[0] = input(s)->scale[0];
        o->scale[1] = input(s)->scale[1];
        o->scale[2] = input(s)->scale[2];
        o->rotation[0] = o->rotation[1] = o->rotation[2] = 0;
        if (input(s)->mode2c == 1)
            o->mode = 0;
        else
            o->mode = 1;
        if (input(s)->mode28 == 1) {
            o->blend[0] = 8;
            o->blend[1] = 10;
        }
        self->state = 1;
    case 1: {
        u32 context[10];
        f32 matrix[16];
        s32 render;
        geometry_effect_place_particle(o, s);
        render = input(s)->mode24 == 0 || (input(s)->mode24 == 1 && o->object == 0);
        if (render) {
            if (o->resource && !unavailable(s->source->owner)) {
                Render *r;
                u16 width;
                u16 height;
                u16 w;
                u16 h;
                w = input(s)->width;
                h = input(s)->height;
                width = w * s->frame;
                height = h * s->frame;
                r = arena_allocate_counted_list0(1, 32);
                r->x = s->scale[0] * o->scale[0];
                r->y = s->scale[1] * o->scale[1];
                r->width = width;
                r->height = height;
                if (s->table)
                    r->index = (u32)pair_table_first_word(s->table, s->index, s->count);
                else
                    r->index = 0;
                r->alpha = (s32)(255.0f * (1.0f + o->alpha));
                r->a = 0;
                r->b = 0;
                r->resource = o->resource;
                draw_context_init_default(context);
                if (input(s)->mode28 == 1) {
                    context[7] = 8;
                    context[8] = 10;
                }
                context[9] = o->context_value;
                draw_context_push(context);
                effect_sprite_draw_facing(r, o->position, o->rotation[2], o->scale, 0, 0);
                draw_context_pop(0);
                if (r)
                    arena_free_list0(r);
            }
        } else {
            place(o, s, matrix);
        }
        if (s->frame > input(s)->limit && -1.0f == o->alpha)
            self->state = 2;
        else
            s->frame++;
        break;
    }
    case 2:
        s->source->owner->count--;
        if (s->source->owner->count == 65535)
            s->source->owner->count = 0;
    case 255:
        if (o->resource && *(u32 *)(o->resource->data + 8))
            texture_cache_release_list(o->resource, 0);
        if (s)
            arena_free_list0(s);
        o->children = 0;
        o->storage = 0;
        o->aux = 0;
        effect_task_clear_callback(self);
        break;
    case 254:
    default:
        break;
    }
}
