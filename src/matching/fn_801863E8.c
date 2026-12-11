typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct MuralScreenDrawHeaderRecord {
    char pad_00[0x14];
    f32 x_14;
} MuralScreenDrawHeaderRecord;

typedef struct MuralScreenDrawHeaderTexture {
    char pad_00[0x20];
    void *data_20;
} MuralScreenDrawHeaderTexture;

typedef struct MuralScreenDrawHeaderOwner {
    char pad_00[4];
    MuralScreenDrawHeaderTexture *texture_04;
} MuralScreenDrawHeaderOwner;

extern MuralScreenDrawHeaderOwner *lbl_803470D0;
extern void *lbl_803470DC;
extern MuralScreenDrawHeaderOwner *lbl_803470E4;
extern const f32 lbl_8034B270;
extern const f32 lbl_8034B274;
extern const f32 lbl_8034B27C;
extern const f32 lbl_8034B280;

extern const s32 lbl_802B4450[11];
extern const s32 lbl_802B447C[6];

extern f32 text_style_get_depth(void);
extern void text_colour_stack_push(void);
extern void text_style_set_colour(s32 color);
extern void text_style_set_depth(f32 scale);
extern void text_colour_stack_pop(s32 mode);
extern void *sprite_file_find_group(void *table, u32 index);
extern void shop_set_entry_texture_record(void *record, s32 kind);
extern void sprite_group_draw_quads_state_default(void *record, void *arg1, void *arg2, void *arg3, f32 value0, f32 value1, f32 value2,
                        f32 value3);
extern void sprite_group_emit_to_ring_state2(void *group, u32 state_flags, u32 state_mode, f32 scale_x, f32 scale_y, f32 depth,
                        f32 angle, f32 rgb, f32 alpha, void *draw_arg);
extern void shop_panel_draw_indexed_variant(s16 x, s16 y, s16 index);
extern void wanted_list_draw_poster_text(s16 x, s16 y, s16 x1, s16 y1, s16 index);
extern void screen_rectangle_draw_textured(s16 x0, s16 y0, s16 x1, s16 y1, void *texture, s16 frame, f32 opacity, f32 depth);

/* Draws the six header resources shifted by x_offset, then the member labels. Resources whose
 * `textured` entry is set use the custom texture draw; plain ones are hidden for ids 9/10 when
 * mode <= 1. */
void mural_screen_draw_header(s16 x_offset, s32 member, s32 mode)
{
    s16 offset;
    s32 ids[6];
    s32 textured[11];
    f32 depth;
    f32 saved;
    MuralScreenDrawHeaderRecord *record;
    s32 i;

    offset = x_offset;
    textured[0] = lbl_802B4450[0];
    textured[1] = lbl_802B4450[1];
    textured[2] = lbl_802B4450[2];
    textured[3] = lbl_802B4450[3];
    textured[4] = lbl_802B4450[4];
    textured[5] = lbl_802B4450[5];
    textured[6] = lbl_802B4450[6];
    textured[7] = lbl_802B4450[7];
    textured[8] = lbl_802B4450[8];
    textured[9] = lbl_802B4450[9];
    textured[10] = lbl_802B4450[10];
    ids[0] = lbl_802B447C[0];
    ids[1] = lbl_802B447C[1];
    ids[2] = lbl_802B447C[2];
    ids[3] = lbl_802B447C[3];
    ids[4] = lbl_802B447C[4];
    ids[5] = lbl_802B447C[5];

    depth = lbl_8034B270;
    saved = text_style_get_depth();
    text_colour_stack_push();
    text_style_set_colour(0xFF201008);

    for (i = 0; i < 6; i++) {
        record = (MuralScreenDrawHeaderRecord *)sprite_file_find_group(lbl_803470DC, ids[i]);
        record->x_14 = (f32)((s32)record->x_14 + offset);
        if (textured[ids[i]] == 0) {
            if (mode > 1 || (mode <= 1 && ids[i] != 9 && ids[i] != 10)) {
                sprite_group_draw_quads_state_default(record, 0, 0, (void *)1, depth, lbl_8034B274, 1.0f, 1.0f);
            }
        } else {
            shop_set_entry_texture_record(record, 0x5D);
            sprite_group_emit_to_ring_state2(record, 0, 0, 1.0f, 1.0f, depth, lbl_8034B274, 1.0f, 1.0f,
                        lbl_803470E4->texture_04->data_20);
        }
        record->x_14 = (f32)((s32)record->x_14 - offset);
        depth += lbl_8034B27C;
    }

    shop_panel_draw_indexed_variant((s16)(offset + 0x134), 0xC1, (s16)member);
    wanted_list_draw_poster_text((s16)(offset + 0x14E), 0x8A, (s16)(offset + 0x203), 0xA9, (s16)member);
    screen_rectangle_draw_textured((s16)(offset + 0x2A), 0xA1, (s16)(offset + 0x12A), 0x1A1, lbl_803470D0->texture_04->data_20, 0,
                1.0f, depth);
    text_style_set_depth(lbl_8034B280);
    text_colour_stack_pop(1);
    text_style_set_depth(saved);
}
