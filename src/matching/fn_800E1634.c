typedef signed int s32;
typedef signed short s16;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;
typedef unsigned char u8;

typedef struct MarkerNameLabelDrawPanel {
    char pad_00[0x14];
    f32 x_14;
    f32 y_18;
} MarkerNameLabelDrawPanel;

typedef struct MarkerNameLabelDrawLabel {
    char pad_00[0x04];
    const char *text_04;
    s32 id_08;
    char pad_0C[0x08];
} MarkerNameLabelDrawLabel;

typedef struct MarkerNameLabelDrawState {
    char pad_00[0x0C];
    f32 x_0C;
} MarkerNameLabelDrawState;

typedef struct MarkerNameLabelDrawObject {
    char pad_00[0x17A];
    u16 id_17A;
    char pad_17C[0xDC];
    f32 alpha_258;
} MarkerNameLabelDrawObject;

extern MarkerNameLabelDrawPanel map_label_sprite_group;
extern MarkerNameLabelDrawLabel route_label_entries[];
extern const f32 lbl_803496CC;
extern const f32 lbl_803496D0;
extern const f32 lbl_803496D4;
extern const f32 lbl_803496D8;
extern const f32 lbl_803496DC;
extern const f32 lbl_803496E0;
extern const f32 lbl_803496E4;

extern void sprite_group_draw_quads_state_default(MarkerNameLabelDrawPanel *panel, s32 arg1, s32 arg2, s32 arg3, f32 a, f32 b, f32 c, f32 alpha);
extern f32 text_style_get_depth(void);
extern void text_style_set_depth(f32 scale);
extern void text_colour_stack_push(void);
extern void text_style_set_colour(s32 color);
extern void text_add_debug_line(s16 x, s16 y, const char *format, ...);
extern void text_colour_stack_pop(s32 value);

static inline const char *find_label(u16 id)
{
    s32 i;

    for (i = 0; i < 0x24; i++) {
        if (id == route_label_entries[i].id_08) {
            return route_label_entries[i].text_04;
        }
    }
    return 0;
}

void marker_name_label_draw(MarkerNameLabelDrawState *state, MarkerNameLabelDrawObject *object)
{
    f32 saved;
    const char *text;
    f32 x;
    f32 y;
    u32 color;
    s32 alpha;

    map_label_sprite_group.x_14 = state->x_0C;
    sprite_group_draw_quads_state_default(&map_label_sprite_group, 0, 0, 1, lbl_803496D0, lbl_803496CC, lbl_803496D4, object->alpha_258);
    saved = text_style_get_depth();
    text_style_set_depth(lbl_803496D8);
    text_colour_stack_push();
    alpha = (s32)(lbl_803496DC * object->alpha_258);
    color = 0xFF201008;
    color &= 0x00FFFFFF;
    color |= (u32)alpha << 24;
    text_style_set_colour(color);
    x = lbl_803496E0 + map_label_sprite_group.x_14;
    y = lbl_803496E4 + map_label_sprite_group.y_18;
    text = find_label(object->id_17A);
    text_add_debug_line((s16)x, (s16)y, text);
    text_colour_stack_pop(1);
    text_style_set_depth(saved);
}
