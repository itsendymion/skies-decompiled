typedef signed int s32;
typedef float f32;

typedef struct FieldQueuedSpritesDrawEffect {
    char pad_00[0x1C];
    f32 scale_1C;
    f32 rate_20;
    f32 offset_24;
    s32 kind_28;
} FieldQueuedSpritesDrawEffect;

extern s32 reset_in_progress;
extern char *field_queued_menu_nodes;
extern FieldQueuedSpritesDrawEffect *field_queued_sprite_groups;
extern s32 field_queued_menu_node_count;
extern s32 field_queued_sprite_group_count;
extern const f32 lbl_80349AF8;
extern const f32 lbl_80349AFC;

extern void field_quads_sort_and_draw(void);
extern void menu_node_draw_sprite_layers(void *entry);
extern void sprite_group_draw_quads_state2_default(FieldQueuedSpritesDrawEffect *effect, s32 a, s32 b, s32 c, f32 scale, f32 x, f32 y, f32 offset);
extern void sprite_group_draw_quads_state_default(FieldQueuedSpritesDrawEffect *effect, s32 a, s32 b, s32 c, f32 scale, f32 x, f32 y, f32 offset);
extern void sprite_group_emit_menu_fourth(FieldQueuedSpritesDrawEffect *effect, s32 a, s32 b, f32 scale, f32 x, f32 y, f32 offset);

void field_queued_sprites_draw(void)
{
    s32 i;
    char *entry;
    FieldQueuedSpritesDrawEffect *effect;

    if (reset_in_progress != 0) {
        return;
    }
    field_quads_sort_and_draw();
    if (field_queued_menu_nodes == 0 || field_queued_sprite_groups == 0) {
        return;
    }
    entry = field_queued_menu_nodes;
    for (i = 0; i < field_queued_menu_node_count; entry += 0xC0, i++) {
        menu_node_draw_sprite_layers(entry);
    }
    effect = field_queued_sprite_groups;
    for (i = 0; i < field_queued_sprite_group_count; effect++, i++) {
        if (effect->kind_28 == 0) {
            sprite_group_draw_quads_state2_default(effect, 0, 0, 1, effect->scale_1C, lbl_80349AF8, lbl_80349AFC, effect->offset_24);
        } else if (effect->kind_28 == 1) {
            sprite_group_draw_quads_state_default(effect, 0, 0, 1, effect->scale_1C, lbl_80349AF8, effect->rate_20, effect->offset_24);
        } else {
            sprite_group_emit_menu_fourth(effect, 0, 1, effect->scale_1C, lbl_80349AF8, lbl_80349AFC, effect->offset_24);
        }
    }
    field_queued_menu_node_count = 0;
    field_queued_sprite_group_count = 0;
}
