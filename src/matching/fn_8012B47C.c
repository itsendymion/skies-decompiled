typedef signed char s8;
typedef signed short s16;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct DrawPayload {
    u8 pad_00[4];
    f32 field_04;
    u8 pad_08[4];
    f32 field_0c;
    u8 pad_10[4];
    void *field_14;
} DrawPayload;

typedef struct DrawResource {
    u8 pad_00[4];
    DrawPayload *payload;
    u8 pad_08[0x0c];
    f32 field_14;
    f32 field_18;
} DrawResource;

typedef struct DrawArg {
    DrawResource *list;
    f32 field_04;
    f32 field_08;
    u32 flags;
    u32 mode;
    f32 field_14;
    f32 field_18;
} DrawArg;

typedef struct NumberArg {
    s16 field_00;
    s16 field_02;
    s8 field_04;
    u8 pad_05[3];
    f32 field_08;
    f32 field_0c;
    u32 color;
} NumberArg;

typedef struct Inner {
    s8 field_00;
    s8 field_01;
    u8 pad_02[2];
    f32 field_04;
    f32 field_08;
    int field_0c;
    int field_10;
    int field_14;
    int field_18;
    f32 field_1c;
    int field_20;
    f32 field_24;
    f32 field_28;
    f32 field_2c;
    void *field_30;
    f32 field_34;
    void *field_38;
    f32 field_3c;
    f32 field_40;
    s8 field_44;
} Inner;

typedef struct Root {
    u8 pad_00[0x24];
    Inner *inner;
    DrawResource **resources;
} Root;

extern Root *ship_status_gauge;
extern void *ship_hud_sprites2;

extern const f32 lbl_8034A3B8;
extern const f32 lbl_8034A3BC;
extern const f32 lbl_8034A3E4;
extern const f32 lbl_8034A3E8;
extern const f32 lbl_8034A3EC;
extern const f32 lbl_8034A3F0;
extern const f32 lbl_8034A3F4;
extern const f32 lbl_8034A3F8;
extern const f32 lbl_8034A3FC;
extern const f32 lbl_8034A400;
extern const f32 lbl_8034A404;
extern const char ship_status_gauge_draw_text;
extern const char ship_status_gauge_draw_number_format;

extern DrawResource *sprite_file_find_group(void *, int);
extern int ship_command_wheel_get_entry6_variant(void);
extern void ship_draw_sprite_group_context_f0(DrawArg *);
extern void ship_status_gauge_draw_value(NumberArg *);
extern f32 text_style_get_depth(void);
extern void text_style_set_depth(f32);
extern void text_style_set_scales(f32, f32);
extern void text_queue_at_position(int, int, const char *);
extern void text_add_debug_line(int, int, const char *, ...);

void ship_status_gauge_draw(void) {
    DrawArg draw;
    NumberArg number;
    DrawResource *base;
    f32 saved_x;
    f32 saved_y;
    f32 value;
    f32 ratio;
    f32 coordinate;
    f32 old_scale;
    u8 red;
    u8 green;
    u8 alpha;
    u8 blue;
    s16 number_x;
    s16 number_y;
    int i;

    for (i = 0; i < 9; i++) {
        if (i == 0) {
            switch (ship_status_gauge->inner->field_10) {
            case 0:
                draw.list = sprite_file_find_group(ship_hud_sprites2, 0x10);
                break;
            case 1:
                draw.list = sprite_file_find_group(ship_hud_sprites2, 0x0e);
                break;
            case 2:
                draw.list = sprite_file_find_group(ship_hud_sprites2, 0x0c);
                break;
            case 3:
                draw.list = sprite_file_find_group(ship_hud_sprites2, 0x0b);
                break;
            case 4:
                draw.list = sprite_file_find_group(ship_hud_sprites2, 0x0f);
                break;
            case 5:
                draw.list = sprite_file_find_group(ship_hud_sprites2, 0x0d);
                break;
            case 6:
                if (ship_command_wheel_get_entry6_variant() == 0) {
                    draw.list = sprite_file_find_group(ship_hud_sprites2, 0x8c);
                } else {
                    draw.list = sprite_file_find_group(ship_hud_sprites2, 0x8d);
                }
                break;
            case 7:
                draw.list = sprite_file_find_group(ship_hud_sprites2, 0x11);
                break;
            default:
                draw.list = sprite_file_find_group(ship_hud_sprites2, 0x8d);
                break;
            }
            saved_x = draw.list->field_14;
            saved_y = draw.list->field_18;
            draw.list->field_14 = ship_status_gauge->resources[i]->field_14;
            draw.list->field_18 = ship_status_gauge->resources[i]->field_18;
            draw.field_04 = lbl_8034A3E4 + lbl_8034A3E8 * (f32)i;
            draw.field_08 = ship_status_gauge->inner->field_08;
            draw.flags = 0;
            draw.mode = 0;
            draw.field_14 = lbl_8034A3BC;
            draw.field_18 = lbl_8034A3BC;
        } else if (i == 4) {
            draw.list = ship_status_gauge->resources[i];
            saved_x = draw.list->field_14;
            saved_y = draw.list->field_18;
            draw.field_04 = lbl_8034A3E4 + lbl_8034A3E8 * (f32)i;
            draw.field_08 = lbl_8034A3B8;
            draw.flags = 0;
            draw.mode = 1;
            draw.field_14 = lbl_8034A3BC;
            draw.field_18 = lbl_8034A3BC;
            draw.list->payload->field_0c = draw.list->payload->field_04 + ship_status_gauge->inner->field_34;
            draw.list->payload->field_14 = ship_status_gauge->inner->field_30;
        } else if (i == 5) {
            draw.list = ship_status_gauge->resources[i];
            base = ship_status_gauge->resources[4];
            saved_x = draw.list->field_14;
            saved_y = draw.list->field_18;
            draw.list->field_14 = base->field_14 + base->payload->field_0c;
            draw.field_04 = lbl_8034A3E4 + lbl_8034A3E8 * (f32)i;
            draw.field_08 = lbl_8034A3B8;
            draw.flags = 0;
            draw.mode = 1;
            draw.field_14 = lbl_8034A3BC;
            draw.field_18 = lbl_8034A3BC;
            draw.list->payload->field_0c = draw.list->payload->field_04 + ship_status_gauge->inner->field_3c;
            draw.list->payload->field_14 = ship_status_gauge->inner->field_38;
        } else {
            draw.list = ship_status_gauge->resources[i];
            saved_x = draw.list->field_14;
            saved_y = draw.list->field_18;
            draw.field_04 = lbl_8034A3E4 + lbl_8034A3E8 * (f32)i;
            draw.field_08 = lbl_8034A3BC;
            draw.flags = 0;
            draw.mode = 0;
            draw.field_14 = lbl_8034A3BC;
            draw.field_18 = lbl_8034A3BC;
        }
        ship_draw_sprite_group_context_f0(&draw);
        draw.list->field_14 = saved_x;
        draw.list->field_18 = saved_y;
    }

    if (ship_status_gauge->inner->field_14 == 1) {
        value = ship_status_gauge->inner->field_28;
        ship_status_gauge->inner->field_40 = lbl_8034A3BC;
    } else {
        value = ship_status_gauge->inner->field_2c;
        if (ship_status_gauge->inner->field_28 != ship_status_gauge->inner->field_2c) {
            ship_status_gauge->inner->field_40 +=
                (f32)ship_status_gauge->inner->field_44 / lbl_8034A3EC;
            if (ship_status_gauge->inner->field_40 <= lbl_8034A3B8 ||
                lbl_8034A3BC < ship_status_gauge->inner->field_40) {
                ship_status_gauge->inner->field_44 *= -1;
            }
        } else {
            ship_status_gauge->inner->field_40 = lbl_8034A3BC;
            ship_status_gauge->inner->field_44 = -1;
        }
    }

    ratio = value / ship_status_gauge->inner->field_24;
    if (ratio > lbl_8034A3F0) {
        alpha = 0xfa;
        blue = 0x20;
        red = (u8)((int)(lbl_8034A3F4 * (lbl_8034A3BC - ratio)) + 0x20);
        green =
            (u8)(0xfa - (int)(lbl_8034A3F8 * (lbl_8034A3BC - ratio)));
    } else {
        alpha = 0xfa;
        blue = 0x20;
        red = (u8)((int)(lbl_8034A3FC *
                         (lbl_8034A3BC - lbl_8034A400 * ratio)) +
                   0xdc);
        green = (u8)(0xc8 -
                     (int)(lbl_8034A404 *
                           (lbl_8034A3BC - lbl_8034A400 * ratio)));
    }

    number_x = 0x23;
    number_y = 0x28;
    number.field_00 = number_x;
    number.field_02 = number_y;
    number.field_04 = (s8)value;
    coordinate = lbl_8034A3E4 + lbl_8034A3E8 * (f32)i;
    number.field_08 = coordinate;
    number.field_0c = ship_status_gauge->inner->field_40;
    number.color = ((u32)alpha << 24) + ((u32)red << 16) + ((u32)green << 8) + blue;
    ship_status_gauge_draw_value(&number);

    old_scale = text_style_get_depth();
    text_style_set_depth(coordinate);
    text_style_set_scales(lbl_8034A3BC, lbl_8034A3BC);
    text_queue_at_position(0x45, 0x28, &ship_status_gauge_draw_text);
    text_add_debug_line(0x51, 0x28, &ship_status_gauge_draw_number_format,
                (int)ship_status_gauge->inner->field_24);
    text_style_set_depth(old_scale);
}
