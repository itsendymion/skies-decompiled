typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct ShopDrawCommandListPanelInner {
    u8 pad_000[0x208];
    s32 frame_208;
} ShopDrawCommandListPanelInner;

typedef struct ShopDrawCommandListPanelResource {
    f32 *data_00;
    ShopDrawCommandListPanelInner *inner_04;
    u8 pad_08[0xC];
    f32 x_14;
    f32 y_18;
} ShopDrawCommandListPanelResource;

typedef struct ShopDrawCommandListPanelTexture {
    u8 pad_00[0x20];
    void *data_20;
} ShopDrawCommandListPanelTexture;

typedef struct ShopDrawCommandListPanelOwner {
    u8 pad_00[4];
    ShopDrawCommandListPanelTexture *texture_04;
} ShopDrawCommandListPanelOwner;

extern void *wanted_list_sprites2;
extern ShopDrawCommandListPanelOwner *wanted_list_sprite_model;
extern ShopDrawCommandListPanelOwner *wanted_poster_picture;

extern f32 text_style_get_depth(void);
extern void text_colour_stack_push(void);
extern void text_style_set_colour(u32 color);
extern void text_style_set_depth(f32 value);
extern void text_colour_stack_pop(s32 mode);
extern ShopDrawCommandListPanelResource *sprite_file_find_group(void *table, s32 index);
extern void sprite_group_draw_quads_state_default(ShopDrawCommandListPanelResource *resource, s32 arg1, s32 arg2, s32 arg3, f32 depth, f32 a, f32 b, f32 scale);
extern void sprite_group_emit_to_ring_state2(ShopDrawCommandListPanelResource *resource, u32 state_flags, u32 state_mode, f32 scale_x, f32 scale_y, f32 depth,
                        f32 angle, f32 rgb, f32 alpha, void *draw_arg);
extern void shop_panel_draw_indexed_variant(s16 x, s16 y, s16 index);
extern void screen_rectangle_draw_textured(s16 x0, s32 y0, s16 x1, s32 y1, void *texture, s16 frame, f32 opacity, f32 depth);
extern void wanted_list_draw_poster_text(s16 x, s16 y, s16 x1, s16 y1, s16 index);
/* Draws the command list panel: the six header resources of wanted_list_sprites2 shifted by x, the
 * selected command title and its frame, then the four footer resources shifted by y and 12
 * units down, and the command label. Plain resources 12 and 13 are skipped when count <= 1;
 * textured footer resources get their frame's fourth colour word set to 0.59 first. */
void shop_draw_command_list_panel(s16 x, s16 y, f32 scale, s32 choice, s32 count)
{
    f32 depth = -2.0f;
    s32 flags[15] = { 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1 };
    s32 first[6] = { 0, 3, 4, 11, 12, 13 };
    s32 second[4] = { 2, 5, 10, 14 };
    ShopDrawCommandListPanelResource *resource;
    f32 saved;
    s32 i;
    s32 label_y;

    saved = text_style_get_depth();
    text_colour_stack_push();
    text_style_set_colour(0xFF201008);
    for (i = 0; i < 6; i++) {
        resource = sprite_file_find_group(wanted_list_sprites2, first[i]);
        resource->x_14 = (f32)((s32)resource->x_14 + x);
        if (flags[first[i]] == 0) {
            if (count > 1 || (count <= 1 && first[i] != 12 && first[i] != 13)) {
                sprite_group_draw_quads_state_default(resource, 0, 0, 1, depth, 0.0f, 1.0f, scale);
            }
        } else {
            sprite_group_emit_to_ring_state2(resource, 0, 0, 1.0f, 1.0f, depth, 0.0f, 1.0f, scale, wanted_list_sprite_model->texture_04->data_20);
        }
        depth += 0.010000001f;
        resource->x_14 = (f32)((s32)resource->x_14 - x);
    }
    /* Matching-only (standing allowance): the redundant (s16) keeps retail's fresh
     * `extsh r3, r28` for the label column instead of reusing the loop's extended x. */
    shop_panel_draw_indexed_variant((s16)x + 0x134, (s32)resource->y_18 + 0x1A, choice);
    screen_rectangle_draw_textured(x + 0x25, 38.0f + resource->y_18, x + 0x125, 256.0f + (38.0f + resource->y_18),
                wanted_poster_picture->texture_04->data_20, 0, 1.0f, depth);
    depth += 0.010000001f;
    for (i = 0; i < 4; i++) {
        resource = sprite_file_find_group(wanted_list_sprites2, second[i]);
        resource->x_14 = (f32)((s32)resource->x_14 + y);
        resource->y_18 += 12.0f;
        if (flags[second[i]] == 0) {
            sprite_group_draw_quads_state_default(resource, 0, 0, 1, depth, 0.0f, 1.0f, scale);
        } else {
            resource->data_00[resource->inner_04->frame_208 * 5 + 3] = 0.59f;
            sprite_group_emit_to_ring_state2(resource, 0, 0, 1.0f, 1.0f, depth, 0.0f, 1.0f, scale, wanted_list_sprite_model->texture_04->data_20);
        }
        depth += 0.010000001f;
        resource->x_14 = (f32)((s32)resource->x_14 - y);
        resource->y_18 -= 12.0f;
    }
    label_y = (s16)(s32)resource->y_18 + 0xD;
    /* Same redundant (s16) as above: retail `extsh r3, r29` before `addi r3, r3, 0x10`. */
    wanted_list_draw_poster_text((s16)y + 0x10, label_y, y + 0x15A, label_y, choice);
    text_style_set_depth(-27.5f);
    text_colour_stack_pop(1);
    text_style_set_depth(saved);
}
