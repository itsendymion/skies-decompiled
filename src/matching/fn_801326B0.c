typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;
typedef struct TexCoord { s16 u; s16 v; } TexCoord;

typedef struct GaugeChild {
    u8 pad_00[4];
    f32 base_04;
    u8 pad_08[4];
    f32 current_0C;
    u8 pad_10[4];
    u32 color_14;
} GaugeChild;

typedef struct Sprite {
    u8 pad_00[4];
    GaugeChild *child_04;
    s32 count_08;
    u8 pad_0C[8];
    f32 x_14;
    f32 y_18;
} Sprite;

typedef struct MemberSlot {
    s32 value_00;
    s32 max_04;
    u8 pad_08[4];
    void *texture_0C;
    s32 tlut_10;
    s32 marked_14;
    s8 marker_18;
    u8 pad_19[3];
} MemberSlot;

typedef struct MenuRecord {
    s8 phase_00;
    s8 pad_01;
    s8 enabled_02;
    s8 active_03;
    s8 direction_04;
    u8 pad_05[3];
    f32 blink_08;
    MemberSlot slots_0C[4];
} MenuRecord;

typedef struct MenuRoot {
    u8 pad_00[0x24];
    MenuRecord *record_24;
    Sprite **sprites_28;
} MenuRoot;

typedef struct DrawArg {
    Sprite *sprite_00;
    f32 x_04;
    f32 y_08;
    u32 flags_0C;
    u32 mode_10;
    f32 scale_x_14;
    f32 scale_y_18;
} DrawArg;

typedef struct Vertex {
    f32 x_00;
    f32 y_04;
    f32 z_08;
    f32 u_0C;
    f32 v_10;
    u32 color_14;
} Vertex;

typedef struct TriangleVertex {
    f32 x_00;
    f32 y_04;
    f32 z_08;
    u32 color_0C;
} TriangleVertex;

extern MenuRoot *ship_third_panel;
extern void *ship_hud_sprites1;

extern const f32 lbl_8034A5C8;
extern const f32 lbl_8034A5CC;
extern const f32 lbl_8034A5D0;
extern const f32 lbl_8034A5D4;
extern const f32 lbl_8034A5D8;
extern const f32 lbl_8034A5DC;
extern const f32 lbl_8034A5E0;
extern const f32 lbl_8034A5E4;
extern const f32 lbl_8034A5E8;
extern const f32 lbl_8034A5EC;
extern const f32 lbl_8034A5F0;
extern const f32 lbl_8034A5F4;
extern const f32 lbl_8034A5F8;
extern const f32 lbl_8034A5FC;
extern const f32 lbl_8034A600;
extern const f32 lbl_8034A604;
extern const f32 lbl_8034A608;
extern const f32 lbl_8034A60C;
extern const f32 lbl_8034A610;
extern const f32 lbl_8034A614;
extern const f32 lbl_8034A618;
extern const f32 lbl_8034A61C;
extern const f32 lbl_8034A620;
extern const f32 lbl_8034A624;
extern const f32 lbl_8034A628;
extern const f32 lbl_8034A62C;
extern const f32 lbl_8034A630;
extern const f32 lbl_8034A634;
extern const f32 lbl_8034A638;
extern const f32 lbl_8034A63C;

extern void render_texture_select_list(void *texture);
extern void render_texture_bind_current_list(s32 tlut);
extern f32 screen_depth_map_range(f32 value);
extern void primitive_begin_textured_strip_2d(s32 mode);
extern void primitive_draw_textured_strip_2d(Vertex *vertices, s32 count);
extern void primitive_end_textured_strip_2d(void);
extern void ship_draw_sprite_group_context_f8(DrawArg *arg);
extern Sprite *sprite_file_find_group(void *table, s32 index);
extern void primitive_coloured_strip_2d(TriangleVertex *vertices, s32 count, s32 mode);

void ship_third_panel_draw(void)
{
    Vertex quad[4];
    TriangleVertex triangle[3];
    DrawArg arg;
    s32 member;
    s32 part;
    s32 marked;
    s8 enabled;
    s32 active;
    f32 blink;
    f32 blink_alpha;
    u32 cursor_color;

    blink = ship_third_panel->record_24->blink_08;
    enabled = ship_third_panel->record_24->enabled_02;
    active = ship_third_panel->record_24->active_03;
    blink += (lbl_8034A5C8 * ship_third_panel->record_24->direction_04) / lbl_8034A5CC;
    if (blink < lbl_8034A5D0 || lbl_8034A5D4 < blink) {
        ship_third_panel->record_24->direction_04 *= -1;
        blink += (lbl_8034A5C8 * ship_third_panel->record_24->direction_04) / lbl_8034A5CC;
    }
    ship_third_panel->record_24->blink_08 = blink;
    blink_alpha = lbl_8034A5D8 * blink;

    for (member = 0; member < 4; member++) {
        s32 bit = 1 << member;
        s32 shown = enabled & bit;
        shown = shown != 0;

        if (shown == 1) {
            s32 tlut = ship_third_panel->record_24->slots_0C[member].tlut_10;
            s32 is_active;
            s32 highlighted;
            s32 has_badge;
            f32 top;
            f32 depth_in;
            f32 scale;

            render_texture_select_list(ship_third_panel->record_24->slots_0C[member].texture_0C);
            render_texture_bind_current_list(tlut);
            marked = ship_third_panel->record_24->slots_0C[member].marked_14;
            is_active = (active & bit) != 0;
            top = lbl_8034A5DC + (f32)(member * 0x30);

            for (part = 0; part < 3; part++) {
                f32 y0;
                f32 y1;
                f32 x0;
                f32 x1;
                TexCoord t0;
                TexCoord t1;
                TexCoord t2;
                TexCoord t3;

                f32 depth;
                u32 color;

                depth_in = lbl_8034A600;
                switch (part) {
                case 0:
                    x0 = lbl_8034A5E0;
                    x1 = lbl_8034A5E4;
                    y0 = top;
                    y1 = lbl_8034A5E8 + top;
                    t0.u = 0;
                    t0.v = 0;
                    t2.u = 0x80;
                    t2.v = 0;
                    t3.u = 0x80;
                    t3.v = 0x80;
                    t1.u = 0;
                    t1.v = 0x80;
                    break;
                case 1:
                    x0 = lbl_8034A5EC;
                    x1 = lbl_8034A5F4;
                    y0 = lbl_8034A5F0 + top;
                    y1 = lbl_8034A5F8 + y0;
                    t0.u = 0;
                    t0.v = 0x80;
                    t2.u = 0x100;
                    t2.v = 0x80;
                    t3.u = 0x100;
                    t3.v = 0xC0;
                    t1.u = 0;
                    t1.v = 0xC0;
                    break;
                case 2:
                    x0 = lbl_8034A5F4;
                    x1 = lbl_8034A5E0;
                    y0 = lbl_8034A5F0 + top;
                    y1 = lbl_8034A5F8 + y0;
                    t0.u = 0;
                    t0.v = 0xC0;
                    t2.u = 0x80;
                    t2.v = 0xC0;
                    t3.u = 0x80;
                    t3.v = 0x100;
                    t1.u = 0;
                    t1.v = 0x100;
                    break;
                default:
                    x0 = lbl_8034A5E0;
                    x1 = lbl_8034A5E4;
                    y0 = top;
                    y1 = lbl_8034A5E8 + top;
                    t0.u = 0;
                    t0.v = 0;
                    t2.u = 0x80;
                    t2.v = 0;
                    t3.u = 0x80;
                    t3.v = 0x80;
                    t1.u = 0;
                    t1.v = 0x80;
                    break;

                }

                quad[0].x_00 = x0;
                quad[0].y_04 = y0;
                quad[0].u_0C = lbl_8034A5FC * t0.u;
                quad[0].v_10 = lbl_8034A5FC * t0.v;
                quad[1].x_00 = x0;
                quad[1].y_04 = y1;
                quad[1].u_0C = lbl_8034A5FC * t1.u;
                quad[1].v_10 = lbl_8034A5FC * t1.v;
                quad[2].x_00 = x1;
                quad[2].y_04 = y0;
                quad[2].u_0C = lbl_8034A5FC * t2.u;
                quad[2].v_10 = lbl_8034A5FC * t2.v;
                quad[3].x_00 = x1;
                quad[3].y_04 = y1;
                quad[3].u_0C = lbl_8034A5FC * t3.u;
                quad[3].v_10 = lbl_8034A5FC * t3.v;

                depth = screen_depth_map_range(depth_in);
                color = 0xFFFFFFFF;
                if (is_active == 1) {
                    color = 0xFF808080;
                }
                quad[0].z_08 = depth;
                quad[0].color_14 = color;
                quad[1].z_08 = depth;
                quad[1].color_14 = color;
                quad[2].z_08 = depth;
                quad[2].color_14 = color;
                quad[3].z_08 = depth;
                quad[3].color_14 = color;
                primitive_begin_textured_strip_2d(1);
                primitive_draw_textured_strip_2d(quad, 4);
                primitive_end_textured_strip_2d();
            }

            /* Retail re-normalises the shared AND (neg/or/srwi; cmpwi 1 at 0x420 and 0x770). */
            highlighted = (active & bit) != 0;
            highlighted = highlighted != 0;
            if (highlighted == 1) {
                scale = lbl_8034A604;
            } else {
                scale = lbl_8034A608;
            }
            for (part = 0; part < 3; part++) {
                switch (part) {
                case 0:
                    arg.sprite_00 = ship_third_panel->sprites_28[part];
                    arg.sprite_00->x_14 = lbl_8034A5EC;
                    arg.sprite_00->y_18 = (f32)(member * 0x30 + 0x62);
                    arg.x_04 = lbl_8034A60C * (f32)part + lbl_8034A600;
                    arg.y_08 = lbl_8034A608;
                    arg.flags_0C = 0;
                    arg.mode_10 = 0;
                    arg.scale_x_14 = scale;
                    arg.scale_y_18 = lbl_8034A608;
                    break;
                case 1:
                {
                    u8 green;
                    u8 red;
                    u8 alpha;
                    u8 blue;
                    s32 value = ship_third_panel->record_24->slots_0C[member].value_00;
                    s32 max = ship_third_panel->record_24->slots_0C[member].max_04;
                    f32 ratio;
                    f32 length;

                    arg.sprite_00 = ship_third_panel->sprites_28[part];
                    arg.sprite_00->x_14 = lbl_8034A610;
                    arg.sprite_00->y_18 = (f32)(member * 0x30 + 0x62);
                    ratio = (f32)value / (f32)max;
                    length = lbl_8034A614 * ratio;
                    arg.sprite_00->child_04->current_0C =
                        arg.sprite_00->child_04->base_04 + length;
                    if (ratio > lbl_8034A604) {
                        alpha = 0xFA;
                        blue = 0x20;
                        green = (s32)(lbl_8034A618 * (lbl_8034A608 - ratio)) + 0x20;
                        red = 0xFA - (s32)(lbl_8034A61C * (lbl_8034A608 - ratio));
                    } else {
                        alpha = 0xFA;
                        blue = 0x20;
                        green = (s32)(lbl_8034A5CC * (lbl_8034A608 - lbl_8034A620 * ratio)) + 0xDC;
                        red = 0xC8 - (s32)(lbl_8034A624 * (lbl_8034A608 - lbl_8034A620 * ratio));
                    }
                    arg.sprite_00->child_04->color_14 =
                        ((u32)alpha << 24) + ((u32)green << 16) +
                        ((u32)red << 8) + blue;
                    arg.sprite_00->child_04->current_0C =
                        arg.sprite_00->child_04->base_04 + length;
                    if (arg.sprite_00->child_04->current_0C ==
                            arg.sprite_00->child_04->base_04 &&
                        value != 0) {
                        arg.sprite_00->child_04->current_0C =
                            lbl_8034A608 + arg.sprite_00->child_04->base_04;
                    }
                    arg.x_04 = lbl_8034A628 * (f32)part + lbl_8034A600;
                    arg.y_08 = lbl_8034A608;
                    arg.flags_0C = 0;
                    arg.mode_10 = 1;
                    arg.scale_x_14 = scale;
                    arg.scale_y_18 = lbl_8034A608;
                    break;
                }
                case 2:
                    arg.sprite_00 = ship_third_panel->sprites_28[part];
                    arg.sprite_00->x_14 = lbl_8034A5E0;
                    arg.sprite_00->y_18 = (f32)(member * 0x30 + 0x4A);
                    arg.x_04 = lbl_8034A60C * (f32)part + lbl_8034A600;
                    arg.y_08 = lbl_8034A608;
                    arg.flags_0C = 0;
                    arg.mode_10 = 0;
                    arg.scale_x_14 = scale;
                    arg.scale_y_18 = lbl_8034A608;
                    break;
                }
                ship_draw_sprite_group_context_f8(&arg);
            }

            /* Retail re-normalises the shared AND (neg/or/srwi; cmpwi 1 at 0x420 and 0x770). */
            has_badge = (active & bit) != 0;
            has_badge = has_badge != 0;
            if (has_badge == 1) {
                arg.sprite_00 = sprite_file_find_group(ship_hud_sprites1, 3);
                arg.sprite_00->x_14 = lbl_8034A5E0;
                arg.sprite_00->y_18 = (f32)(member * 0x30 + 0x4A);
                arg.x_04 = lbl_8034A62C;
                arg.y_08 = lbl_8034A608;
                arg.flags_0C = 0;
                arg.mode_10 = 0;
                arg.scale_x_14 = lbl_8034A608;
                arg.scale_y_18 = lbl_8034A608;
                ship_draw_sprite_group_context_f8(&arg);
            }

            if (marked == 1) {
                s8 marker;

                arg.sprite_00 = sprite_file_find_group(ship_hud_sprites1, 4);
                cursor_color = ((u32)blink_alpha << 24) | 0x00FF9632;
                arg.sprite_00->child_04->color_14 = cursor_color;
                arg.sprite_00->x_14 = lbl_8034A630;
                arg.sprite_00->y_18 = (f32)(member * 0x30 + 0x48);
                arg.x_04 = lbl_8034A634;
                arg.y_08 = lbl_8034A608;
                arg.flags_0C = 0;
                arg.mode_10 = 1;
                arg.scale_x_14 = lbl_8034A608;
                arg.scale_y_18 = lbl_8034A608;
                ship_draw_sprite_group_context_f8(&arg);

                marker = ship_third_panel->record_24->slots_0C[member].marker_18;
                if (marker != -1) {
                    s32 k;
                    f32 depth;

                    triangle[0].x_00 = lbl_8034A638;
                    triangle[0].y_04 = lbl_8034A63C + (f32)(marker * 25);
                    triangle[1].x_00 = lbl_8034A630;
                    triangle[1].y_04 = (f32)(member * 0x30 + 0x48);
                    triangle[2].x_00 = lbl_8034A630;
                    triangle[2].y_04 = (f32)(member * 0x30 + 0x5A);
                    depth = screen_depth_map_range(depth_in);
                    /* Retail writes vertex 0 three times; vertices 1 and 2
                     * keep uninitialized depth/colour. */
                    for (k = 0; k < 3; k++) {
                        triangle[0].color_0C = cursor_color;
                        triangle[0].z_08 = depth;
                    }
                    primitive_coloured_strip_2d(triangle, 3, 1);
                }
            }
        }
    }
}
