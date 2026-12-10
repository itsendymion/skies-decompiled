typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct Fn801D81C0Entry {
    u32 source_index;
    f32 x;
    f32 y;
    f32 z;
    f32 w;
    u32 color;
    u8 rest[0x1C];
} Fn801D81C0Entry;

typedef struct Fn801D81C0Table {
    void *records;
    Fn801D81C0Entry *entries;
    u32 count;
    u8 pad_0C[8];
    f32 base_x;
    f32 base_y;
} Fn801D81C0Table;

typedef struct Fn801D81C0Input {
    s32 mode;
    s16 x;
    s16 y;
    f32 index;
} Fn801D81C0Input;

typedef struct Fn801D81C0Rect {
    s16 width;
    s16 height;
    s16 halfWidth;
    s16 halfHeight;
    s16 left;
    s16 top;
    s16 right;
    s16 bottom;
    s16 u;
    s16 v;
} Fn801D81C0Rect;

typedef struct Fn801D81C0Sprite {
    f32 x;
    f32 y;
    f32 z;
    f32 scaleX;
    f32 scaleY;
    s32 index;
    void *owner;
    Fn801D81C0Rect *rect;
} Fn801D81C0Sprite;

typedef struct Fn801D81C0Color {
    f32 r, g, b, a;
} Fn801D81C0Color;

typedef struct Fn801D81C0Context {
    u32 words[10];
} Fn801D81C0Context;

extern const f32 lbl_8034BE10;
extern const f32 lbl_8034BE18;
extern const f32 lbl_8034BE28;
extern const f32 lbl_8034BE2C;

extern s32 sprite_group_can_draw(Fn801D81C0Table *table);
extern Fn801D81C0Rect *sprite_frame_table_build(Fn801D81C0Table *table);
extern void sprite_frame_table_free(void *object);
extern Fn801D81C0Sprite *sprite_ring_next_record(void);
extern void draw_context_init_default(Fn801D81C0Context *context);
extern s32 draw_context_push(Fn801D81C0Context *context);
extern void packed_colour_to_scaled_floats(u32 color, Fn801D81C0Color *out, f32 rgb, f32 alpha);
extern void chunk_cpu_set_four_values(Fn801D81C0Color *color);
extern f32 screen_depth_map_range(f32 depth);
extern void sprite_draw_record(void *sprite, s32 frame, s32 mode, f32 depth);
extern void draw_context_pop(s32 mode);
extern void draw_context_reapply_full(void);

void sprite_group_draw_through_ring(Fn801D81C0Table *table, Fn801D81C0Input *input, u32 flags, u32 stretch,
                 void *owner, f32 depth, f32 rgb, f32 alpha)
{
    Fn801D81C0Context context;
    Fn801D81C0Color color;
    s32 i;
    Fn801D81C0Sprite *sprite;
    Fn801D81C0Rect *rects;

    if (sprite_group_can_draw(table) == 0) {
        return;
    }
    rects = sprite_frame_table_build(table);
    draw_context_init_default(&context);
    context.words[2] |= flags;
    if (stretch == 1) {
        context.words[7] = 8;
        context.words[8] = 10;
    }
    draw_context_push(&context);
    if (depth > lbl_8034BE28) {
        depth = lbl_8034BE28;
    }
    if (rgb < lbl_8034BE10) {
        rgb = lbl_8034BE10;
    }
    if (alpha < lbl_8034BE10) {
        alpha = lbl_8034BE10;
    }
    if (lbl_8034BE18 < alpha) {
        alpha = lbl_8034BE18;
    }
    for (i = 0; (u32)i < table->count; i++) {
        sprite = sprite_ring_next_record();
        sprite->owner = owner;
        sprite->index = (s32)input->index;
        sprite->scaleX = lbl_8034BE18;
        sprite->scaleY = lbl_8034BE18;
        sprite->rect = rects;
        sprite->rect->halfWidth = input->x;
        sprite->rect->halfHeight = input->y;
        sprite->x = table->base_x + table->entries[i].x + rects[i].halfWidth;
        sprite->y = table->base_y + table->entries[i].y + rects[i].halfHeight;
        packed_colour_to_scaled_floats(table->entries[i].color, &color, rgb, alpha);
        chunk_cpu_set_four_values(&color);
        sprite_draw_record(sprite, i, input->mode, screen_depth_map_range(lbl_8034BE2C * (f32)i + depth));
    }
    draw_context_pop(0);
    draw_context_reapply_full();
    sprite_frame_table_free(rects);
}
