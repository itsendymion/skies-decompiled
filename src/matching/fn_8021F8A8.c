/* Multi-state pulse effect update, sibling of window_effect_sweeping_icon_row_task. */
typedef signed short s16;
typedef unsigned int u32;
typedef unsigned char u8;
typedef signed int s32;
typedef float f32;
typedef double f64;

typedef struct EffectResource
{
    u32 flags;
    u8 pad_04[0x8c];
    f32 field_90;
    f32 field_94;
    u8 pad_98[0x164];
    s16 field_1FC;
} EffectResource;

typedef struct EffectInner
{
    EffectResource *resource;
    u32 field_04;
    u32 field_08;
    f32 field_0C;
    f32 field_10;
    f32 field_14;
    f32 field_18;
    f32 field_1C;
    u32 field_20;
    u8 pad_24[4];
    s16 *pair_28;
    u8 pad_2C[0x14];
    f32 field_40;
    f32 field_44;
    f32 field_48;
    u8 pad_4C[2];
    s16 field_4E;
    s16 field_50;
    s16 field_52;
    s16 field_54;
    u8 pad_56[6];
    s16 field_5C;
    s16 field_5E;
} EffectInner;

typedef struct EffectState
{
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[6];
    f32 field_20;
    EffectInner *inner;
    s16 *input;
} EffectState;

typedef struct EffectPair
{
    s16 first;
    s16 second;
} EffectPair;

typedef struct EffectQuad
{
    s16 first;
    s16 second;
    s16 third;
    s16 fourth;
} EffectQuad;

typedef struct EffectContext
{
    u32 words[10];
} EffectContext;

extern const f32 lbl_8034C534, lbl_8034C538, lbl_8034C53C;
extern const f32 lbl_8034C540, lbl_8034C56C, lbl_8034C570;
extern const f32 lbl_8034C574, lbl_8034C578;
extern const f64 lbl_8034C548;
extern void window_effect_set_sprite_frame(EffectInner *, const EffectPair *, const EffectQuad *,
                        s16);
extern f32 angle_sine_16bit(s32);
extern void draw_context_init_default(EffectContext *);
extern s32 draw_context_push(const EffectContext *);
extern f32 screen_depth_map_range(f32);
extern void sprite_draw_record(void *sprite, s32 frame, s32 mode, f32 depth);
extern void draw_context_pop(s32);

void window_effect_pulsing_icon_task(EffectState *self)
{
    EffectInner *inner = self->inner;
    f32 *anchor;
    s32 updated = 0;
    EffectResource *resource = inner->resource;
    anchor = (f32 *)((u8 *)resource + inner->field_54 * 0x24 + 0x9c);
    switch (self->state_19)
    {
    case 0:
        if (inner->field_04 == 0 || (u32)(inner->field_08 + 0x10000) == 0xffff)
        {
            resource->flags = resource->flags & 0xefffffff;
            self->state_19 = 4;
            break;
        }
        else
        {
            EffectPair pair;
            EffectQuad quad;
            pair.second = 24;
            pair.first = 24;
            quad.second = 0;
            quad.first = 0;
            quad.fourth = 192;
            quad.third = 192;
            window_effect_set_sprite_frame(inner, &pair, &quad, 0);
            inner->field_0C = lbl_8034C56C + anchor[1];
            inner->field_10 = lbl_8034C56C + anchor[2];
            inner->field_18 = lbl_8034C534;
            inner->field_1C = lbl_8034C534;
            inner->field_50 = inner->field_4E;
            inner->field_40 = lbl_8034C534;
            inner->field_44 = lbl_8034C538;
            inner->field_5C = 30;
            self->field_20 = inner->field_48;
            inner->field_14 = lbl_8034C538;
            if (inner->field_50 == 0)
                self->state_19 = 1;
            else
            {
                self->state_19 = 2;
                inner->field_50--;
                break;
            }
        }
    /* State zero deliberately falls through when no delay remains. */
    case 1:
        inner->resource->flags = inner->resource->flags | 0x01000000;
        inner->field_5C--;
        if (inner->field_5C <= 0)
            self->state_19 = 3;
        inner->field_44 += lbl_8034C570;
        if (inner->field_44 >= lbl_8034C574)
            inner->field_44 -= lbl_8034C574;
        {
            f32 scaled = (lbl_8034C578 / (f32)(30 - inner->field_5C)) * angle_sine_16bit((s32)(lbl_8034C53C * inner->field_44));
            f32 offset = lbl_8034C534 + scaled;
            inner->field_18 = offset;
            inner->field_1C = offset;
        }
        updated = 1;
        break;
    case 2:
        resource->flags = resource->flags | 0x01000000;
        inner->field_18 = lbl_8034C534;
        inner->field_1C = lbl_8034C534;
        inner->field_50--;
        if (inner->field_50 <= 0)
            self->state_19 = 1;
        updated = 1;
        break;
    case 3:
        resource->flags = resource->flags | 0x01000000;
        inner->field_5C--;
        if (inner->field_5C < 0)
        {
            inner->resource->flags = inner->resource->flags & ~0x01000000;
            inner->resource->flags = inner->resource->flags | 0x00200000;
            inner->resource->field_1FC = 30;
            self->state_19 = 4;
        }
        updated = 1;
        break;
    case 4:
        self->state_19 = 5;
        break;
    case 5:
        self->flags_18 |= 0x40;
        break;
    }
    if (updated == 1)
    {
        EffectContext context;
        f32 depth;
        inner->field_0C = lbl_8034C56C + anchor[1];
        inner->field_10 = lbl_8034C56C + anchor[2];
        draw_context_init_default(&context);
        ((f32 *)context.words)[3] = inner->field_40;
        ((f32 *)context.words)[4] = lbl_8034C534;
        ((f32 *)context.words)[5] = lbl_8034C534;
        ((f32 *)context.words)[6] = lbl_8034C534;
        depth = (lbl_8034C540 + inner->field_48) - lbl_8034C548 * inner->field_4E;
        if (draw_context_push(&context))
        {
            sprite_draw_record(&inner->field_0C, 0, 0x22, screen_depth_map_range(depth));
            draw_context_pop(0);
        }
    }
}
