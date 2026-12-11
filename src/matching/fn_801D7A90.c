typedef signed short s16;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct PlainSpriteDrawRecord {
    u16 id_00;
    u16 pad_02;
    u32 pad_04;
    f32 depth_08;
    f32 index_0C;
    u32 flags_10;
    u32 stretch_14;
    f32 scale_18;
    f32 alpha_1C;
    u32 pad_20;
    u32 color_24;
    u32 pad_28[3];
    f32 x_34;
    f32 y_38;
    f32 width_3C;
    f32 height_40;
    f32 offsetX_44;
    f32 offsetY_48;
} PlainSpriteDrawRecord;

typedef struct PlainSpriteDrawColor {
    f32 r, g, b, a;
} PlainSpriteDrawColor;

typedef struct PlainSpriteDrawRect {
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
} PlainSpriteDrawRect;

typedef struct PlainSpriteDrawSprite {
    f32 x;
    f32 y;
    f32 z;
    f32 scaleX;
    f32 scaleY;
    s32 index;
    void *owner;
    PlainSpriteDrawRect *rect;
} PlainSpriteDrawSprite;

typedef struct PlainSpriteDrawContext {
    u32 words[10];
} PlainSpriteDrawContext;


extern void draw_context_init_default(PlainSpriteDrawContext *);
extern s32 draw_context_push(PlainSpriteDrawContext *);
extern void packed_colour_to_scaled_floats(u32, PlainSpriteDrawColor *, f32, f32);
extern void chunk_cpu_set_four_values(PlainSpriteDrawColor *);
extern f32 screen_depth_map_range(f32);
extern void sprite_draw_record(void *sprite, s32 frame, s32 mode, f32 depth);
extern void draw_context_pop(s32);
extern void draw_context_reapply_full(void);

void plain_sprite_draw(void *owner, PlainSpriteDrawRecord *record)
{
    PlainSpriteDrawContext context;
    PlainSpriteDrawSprite sprite;
    PlainSpriteDrawRect rect;
    PlainSpriteDrawColor color;

    if (owner == 0) {
        return;
    }
    if (record->id_00 == 0) {
        return;
    }
    draw_context_init_default(&context);
    context.words[2] |= record->flags_10;
    if (record->stretch_14 != 0) {
        context.words[7] = 8;
        context.words[8] = 10;
    }
    draw_context_push(&context);
    rect.width = (s32)record->width_3C;
    rect.height = (s32)record->height_40;
    rect.halfWidth = (s32)(record->width_3C / 2.0f);
    rect.halfHeight = (s32)(record->height_40 / 2.0f);
    rect.left = (s32)record->x_34;
    rect.top = (s32)record->y_38;
    rect.right = (s32)(record->x_34 + record->width_3C);
    rect.bottom = (s32)(record->y_38 + record->height_40);
    rect.u = 0;
    rect.v = 0;
    sprite.owner = owner;
    sprite.index = (s32)record->index_0C;
    sprite.scaleX = 1.0f;
    sprite.scaleY = 1.0f;
    sprite.x = record->width_3C / 2.0f + record->offsetX_44;
    sprite.y = record->height_40 / 2.0f + record->offsetY_48;
    sprite.rect = &rect;
    packed_colour_to_scaled_floats(record->color_24, &color, record->scale_18, record->alpha_1C);
    chunk_cpu_set_four_values(&color);
    sprite_draw_record(&sprite, 0, 0x23, screen_depth_map_range(record->depth_08));
    draw_context_pop(0);
    draw_context_reapply_full();
}
