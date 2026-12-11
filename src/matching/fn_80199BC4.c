typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct MenuNodeDrawSpriteLayersContext {
    u32 words[10];
} MenuNodeDrawSpriteLayersContext;

typedef struct MenuNodeDrawSpriteLayersText {
    u8 pad_00[0x14];
    f32 x_14;
    f32 y_18;
} MenuNodeDrawSpriteLayersText;

typedef struct MenuNodeDrawSpriteLayersMenu {
    u8 pad_00[0x2C];
    f32 x_2C;
    f32 y_30;
    f32 x_34;
    f32 y_38;
    f32 depth_3C;
    u8 pad_40[0x74 - 0x40];
    f32 top_74;
    f32 left_78;
    s32 flags_7C;
    u32 flags_80;
    u8 pad_84[0x8C - 0x84];
    f32 width_8C;
    f32 extra_90;
    MenuNodeDrawSpriteLayersText **items_94;
    f32 *item_offsets_98;
    s8 item_count_9C;
    u8 pad_9D[3];
    MenuNodeDrawSpriteLayersText **labels_A0;
    f32 *label_offsets_A4;
    s8 label_count_A8;
    u8 pad_A9[3];
    MenuNodeDrawSpriteLayersText **values_AC;
    f32 *value_offsets_B0;
    s8 value_count_B4;
    u8 pad_B5[3];
    MenuNodeDrawSpriteLayersText *title_B8;
} MenuNodeDrawSpriteLayersMenu;

extern const f32 lbl_8034B520;
extern const f32 lbl_8034B524;

extern void draw_context_init_default(MenuNodeDrawSpriteLayersContext *context);
extern int draw_context_push(const MenuNodeDrawSpriteLayersContext *context);
extern void draw_context_pop(int mode);
extern void draw_context_reapply_full(void);
extern void sprite_group_draw_quads_default(void *text, f32 y, f32 x, f32 depth, f32 width, u32 arg1, u32 arg2, int arg3);
extern void sprite_group_emit_menu(void *text, f32 y, f32 x, f32 depth, f32 width, u32 arg1, u32 arg2);

void menu_node_draw_sprite_layers(MenuNodeDrawSpriteLayersMenu *menu)
{
    MenuNodeDrawSpriteLayersContext context;
    f32 depth = menu->depth_3C;
    s32 i;

    draw_context_init_default(&context);
    context.words[2] |= menu->flags_80;
    if (menu->flags_7C == 1) {
        context.words[7] = 8;
        context.words[8] = 10;
    }
    draw_context_push(&context);
    if (menu->title_B8 != 0) {
        menu->title_B8->x_14 = menu->x_34;
        menu->title_B8->y_18 = menu->y_38;
        sprite_group_draw_quads_default(menu->title_B8, menu->top_74 - lbl_8034B520, menu->left_78, depth, menu->width_8C + menu->extra_90, menu->flags_80, menu->flags_7C, 1);
    }
    for (i = 0; i < menu->label_count_A8; i++) {
        menu->labels_A0[i]->x_14 = menu->x_2C + menu->label_offsets_A4[i * 2];
        menu->labels_A0[i]->y_18 = menu->y_30 + menu->label_offsets_A4[i * 2 + 1];
        sprite_group_draw_quads_default(menu->labels_A0[i], 10.0f * (f32)i + menu->top_74, menu->left_78, depth, menu->width_8C + menu->extra_90, menu->flags_80, menu->flags_7C, 0);
    }
    for (i = 0; i < menu->item_count_9C; i++) {
        menu->items_94[i]->x_14 = menu->x_2C + menu->item_offsets_98[i * 2];
        menu->items_94[i]->y_18 = menu->y_30 + menu->item_offsets_98[i * 2 + 1];
        sprite_group_draw_quads_default(menu->items_94[i], 10.0f * (f32)i + (10.0f * (f32)menu->label_count_A8 + menu->top_74), menu->left_78, depth, menu->width_8C + menu->extra_90, menu->flags_80, menu->flags_7C, 1);
    }
    for (i = 0; i < menu->value_count_B4; i++) {
        menu->values_AC[i]->x_14 = menu->x_2C + menu->value_offsets_B0[i * 2];
        menu->values_AC[i]->y_18 = menu->y_30 + menu->value_offsets_B0[i * 2 + 1];
        sprite_group_emit_menu(menu->values_AC[i], 10.0f * (f32)i + (10.0f * (f32)(menu->label_count_A8 + menu->item_count_9C) + menu->top_74), menu->left_78, depth, menu->width_8C + menu->extra_90, menu->flags_80, menu->flags_7C);
    }
    draw_context_pop(0);
    draw_context_reapply_full();
}
