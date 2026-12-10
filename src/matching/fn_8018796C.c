typedef signed char s8;
typedef signed short s16;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct PartyFlags {
    u8 pad_00[0x0C];
    u32 dimmed;
} PartyFlags;

typedef struct PartyOwner {
    u8 pad_00[8];
    PartyFlags *flags;
} PartyOwner;

typedef struct PartyIconState {
    u8 pad_00[0x2C];
    f32 x;
    f32 y;
    u8 pad_34[0x40];
    f32 depth;
    f32 scale;
    void *arg7C;
    void *arg80;
    u8 pad_84[0x38];
    PartyOwner *owner;
} PartyIconState;

typedef struct SpriteColor {
    u8 pad_00[0x14];
    u32 color;
} SpriteColor;

typedef struct Resource {
    u8 pad_00[4];
    SpriteColor *tint;
    u8 pad_08[0x0C];
    f32 x;
    f32 y;
} Resource;

typedef struct PartyRecord {
    u8 pad_00[0x0F];
    s8 category;
    u8 pad_10[0x4C];
} PartyRecord;

extern void *field_menu_sprites2;
extern u32 event_flag_bits[];
extern PartyRecord game_progress[];
extern const f32 lbl_8034B2C0;
extern const f32 lbl_8034B2C4;
extern const f32 lbl_8034B2D0;
extern const f32 lbl_8034B2D4;

extern f32 text_style_get_depth(void);
extern void text_style_set_depth(f32 depth);
extern void text_colour_stack_push(void);
extern void text_style_set_colour(u32 color);
extern void text_colour_stack_pop(int count);
extern Resource *sprite_file_find_group(void *table, int index);
extern void sprite_group_draw_quads_state2_default(Resource *resource, f32 depth, f32 scale, f32 rgb,
                        f32 alpha, void *arg0, void *arg1, int flag);

static inline u32 party_icon_mask(void) {
    u32 mask;
    int j;

    mask = 0;
    for (j = 0x402; j < 0x408; j++) {
        if (((event_flag_bits[(u32)j >> 5] & (1u << (j & 31))) != 0) & 1U)
            mask |= 1u << (j - 0x402);
    }
    return mask;
}

void command_row_draw_member_icons(PartyIconState *state) {
    f32 saved_depth;
    u32 enabled;
    int origin_x;
    int origin_y;
    s16 i;
    PartyOwner *owner;

    origin_x = (int)state->x;
    origin_y = (int)state->y;
    owner = state->owner;
    saved_depth = text_style_get_depth();
    text_style_set_depth(lbl_8034B2C0 + state->depth);
    text_colour_stack_push();
    text_style_set_colour(0xFF201008);

    enabled = party_icon_mask();

    for (i = 0; i < 6; i++) {
        Resource *icon;
        Resource *overlay;
        f32 rgb;

        if ((int)(((enabled & (1u << i)) != 0) & 1U) == 1) {
            if ((owner->flags->dimmed & (1u << i)) == 0) {
                rgb = lbl_8034B2D0;
            } else {
                rgb = lbl_8034B2C4;
            }

            switch (i) {
            case 0:
                icon = sprite_file_find_group(field_menu_sprites2, 0x48);
                break;
            case 1:
                icon = sprite_file_find_group(field_menu_sprites2, 0x49);
                break;
            case 2:
                icon = sprite_file_find_group(field_menu_sprites2, 0x4A);
                break;
            case 3:
                icon = sprite_file_find_group(field_menu_sprites2, 0x4B);
                break;
            case 4:
                icon = sprite_file_find_group(field_menu_sprites2, 0x4C);
                break;
            case 5:
                icon = sprite_file_find_group(field_menu_sprites2, 0x4D);
                break;
            }

            overlay = sprite_file_find_group(field_menu_sprites2, 0x4E);
            switch (game_progress[i].category) {
            case 0:
                overlay->tint->color = 0xFF20FF0A;
                break;
            case 1:
                overlay->tint->color = 0xFFFF4020;
                break;
            case 2:
                overlay->tint->color = 0xFFC800FF;
                break;
            case 3:
                overlay->tint->color = 0xFF0096FF;
                break;
            case 4:
                overlay->tint->color = 0xFFFFC800;
                break;
            case 5:
                overlay->tint->color = 0xFFDCDCDC;
                break;
            }

            icon->x = (s16)origin_x + 0x16 + i * 0x30;
            icon->y = (s16)origin_y + 0x0C;
            sprite_group_draw_quads_state2_default(icon, lbl_8034B2C0 + state->depth, state->scale, rgb,
                        lbl_8034B2C4, state->arg80, state->arg7C, 1);

            overlay->x = (s16)origin_x + 0x16 + i * 0x30;
            overlay->y = (s16)origin_y + 0x0C;
            sprite_group_draw_quads_state2_default(overlay, lbl_8034B2D4 + (lbl_8034B2C0 + state->depth),
                        state->scale, rgb, lbl_8034B2C4, state->arg80,
                        state->arg7C, 1);
        }
    }

    text_colour_stack_pop(1);
    text_style_set_depth(saved_depth);
}
