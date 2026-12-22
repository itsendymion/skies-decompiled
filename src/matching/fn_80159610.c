typedef signed short s16;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct ShipGaugeWindowDrawPortraitsContext {
    u32 words[10];
} ShipGaugeWindowDrawPortraitsContext;

typedef struct ShipGaugeWindowDrawPortraitsPayload {
    char pad_00[0x10];
    s16 field_10;
    char pad_12[0x60];
    s16 field_72;
    void *resource_74;
    char pad_78[0x178];
    u8 alpha_1f0;
} ShipGaugeWindowDrawPortraitsPayload;

typedef struct ShipGaugeWindowDrawPortraitsPacket {
    f32 field_00;
    f32 field_04;
    f32 field_08;
    f32 field_0C;
    f32 field_10;
    u32 color_14;
    f32 field_18;
    f32 field_1C;
    f32 field_20;
    f32 field_24;
    f32 field_28;
    u32 color_2C;
    f32 field_30;
    f32 field_34;
    f32 field_38;
    f32 field_3C;
    f32 field_40;
    u32 color_44;
    f32 field_48;
    f32 field_4C;
    f32 field_50;
    f32 field_54;
    f32 field_58;
    u32 color_5C;
} ShipGaugeWindowDrawPortraitsPacket;

extern void *ship_gauge_textures;
extern void *ship_gauge_texture_names[];
extern double lbl_8034A938;
extern const f32 lbl_8034A948;
extern const f32 lbl_8034A95C;
extern const f32 lbl_8034A960;
extern const f32 lbl_8034A964;
extern const f32 lbl_8034A968;
extern const f32 lbl_8034A96C;
extern const f32 lbl_8034A970;
extern const f32 lbl_8034A974;
extern const f32 lbl_8034A978;
extern const f32 lbl_8034A97C;
extern const f32 lbl_8034A980;

extern void draw_context_init_default(ShipGaugeWindowDrawPortraitsContext *context);
extern int draw_context_push(const ShipGaugeWindowDrawPortraitsContext *context);
extern void render_texture_select_list(void *resource);
extern void status_window_select_texture(void *table, s16 index);
extern int status_window_find_texture_by_prefix(void *table, const signed char *name);
extern f32 screen_depth_map_range(f32 value);
extern void primitive_textured_strip_2d(ShipGaugeWindowDrawPortraitsPacket *packet, int mode, int flags);
extern int draw_context_pop(int mode);

#pragma fp_contract on
void ship_gauge_window_draw_portraits(ShipGaugeWindowDrawPortraitsPayload *payload)
{
    ShipGaugeWindowDrawPortraitsContext context;
    ShipGaugeWindowDrawPortraitsPacket packet;
    f32 first_plus;
    f32 second_plus;
    f32 first;
    f32 second;
    u32 color;
    s16 name_index;
    u8 name_index8;
    f32 alpha;
    f32 value_a978;
    f32 value_a974;

    draw_context_init_default(&context);
    if (draw_context_push(&context) == 0) {
        return;
    }

    if (payload->field_10 == 0) {
        first = lbl_8034A960;
        first_plus = lbl_8034A948;
    } else {
        first = lbl_8034A964;
        first_plus = lbl_8034A96C * (f32)payload->field_10 + lbl_8034A968;
    }

    second = lbl_8034A970 + first;
    second_plus = lbl_8034A970 + first_plus;

    if (payload->resource_74 != 0) {
        render_texture_select_list(payload->resource_74);
        status_window_select_texture(payload->resource_74, payload->field_72);
    } else {
        render_texture_select_list(ship_gauge_textures);
        name_index = (s16)status_window_find_texture_by_prefix(ship_gauge_textures, (const signed char *)ship_gauge_texture_names[2]);
        status_window_select_texture(ship_gauge_textures, name_index);
    }

    alpha = screen_depth_map_range(lbl_8034A95C);
    value_a974 = lbl_8034A974;
    value_a978 = lbl_8034A978;
    color = (u32)payload->alpha_1f0 | 0xFFFFFF00;
    packet.field_00 = first;
    packet.field_04 = first_plus;
    packet.field_0C = value_a974;
    packet.field_10 = value_a974;
    packet.field_18 = first;
    packet.field_1C = second_plus;
    packet.field_24 = value_a974;
    packet.field_28 = value_a978;
    packet.field_30 = second;
    packet.field_34 = first_plus;
    packet.field_3C = value_a978;
    packet.field_40 = value_a974;
    packet.field_48 = second;
    packet.field_4C = second_plus;
    packet.field_54 = value_a978;
    packet.field_58 = value_a978;
    packet.field_08 = alpha;
    packet.color_14 = color;
    packet.field_20 = alpha;
    packet.color_2C = color;
    packet.field_38 = alpha;
    packet.color_44 = color;
    packet.field_50 = alpha;
    packet.color_5C = color;
    primitive_textured_strip_2d(&packet, 4, 1);

    render_texture_select_list(ship_gauge_textures);
    name_index8 = (u8)status_window_find_texture_by_prefix(ship_gauge_textures, (const signed char *)ship_gauge_texture_names[3]);
    status_window_select_texture(ship_gauge_textures, (s16)name_index8);
    alpha = screen_depth_map_range(lbl_8034A97C);
    color = (u32)payload->alpha_1f0 | 0xDCDCDC00;
    packet.field_08 = alpha;
    packet.field_28 = lbl_8034A980;
    packet.field_3C = lbl_8034A980;
    packet.field_54 = lbl_8034A980;
    packet.field_58 = lbl_8034A980;
    packet.color_14 = color;
    packet.field_20 = alpha;
    packet.color_2C = color;
    packet.field_38 = alpha;
    packet.color_44 = color;
    packet.field_50 = alpha;
    packet.color_5C = color;
    primitive_textured_strip_2d(&packet, 4, 1);
    draw_context_pop(0);
}
#pragma fp_contract reset
