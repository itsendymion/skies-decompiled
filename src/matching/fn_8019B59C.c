typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef float f32;
typedef struct Resource { u8 pad_00[0x14]; f32 x_14; f32 y_18; } Resource;
typedef struct Table { u8 pad_00[0x44]; s32 page_44; } Table;
typedef struct Context { Table *table_00; } Context;
typedef struct Manager { u8 pad_00[0x24]; Context *context_24; } Manager;
typedef struct Item { s16 id_00; s16 code_02; } Item;
typedef struct Sequence { s16 count_00; Item items_02[12]; } Sequence;
typedef struct Sub { u8 pad_00[0x8]; Sequence *sequence_08; } Sub;
typedef struct Object { u8 pad_00[0x2C]; f32 x_2C; f32 y_30; u8 pad_34[0x40]; f32 scale_74; u8 pad_78[0x44]; Sub *sub_BC; } Object;
extern Manager *field_menu_root;
extern void *field_menu_sprites3;
extern f32 lbl_8034B578;
extern f32 lbl_8034B580;
extern f32 lbl_8034B584;
extern char sequence_panel_draw_item_page_text1[];
extern char sequence_panel_draw_item_page_text2[];
__declspec(section ".sdata2") extern char sequence_panel_draw_item_page_number_format[];
__declspec(section ".sdata2") extern char sequence_panel_draw_counters_number_format[];
extern f32 text_style_get_depth(void);
extern void text_style_set_depth(f32);
extern void text_colour_stack_push(void);
extern void text_style_set_colour(s32);
extern void text_colour_stack_pop(s32);
extern void text_queue_at_position(s16, s16, void *);
extern void text_add_debug_line(s16, s16, void *, ...);
extern s32 field_menu_gold_found(void);
extern void *item_data_row(s16);
extern s32 vm_exploration_count_stub(Sequence *);
extern Resource *sprite_file_find_group(void *, s32);
extern void sprite_group_emit_menu_fourth(Resource *, s32, s32, f32, f32, f32, f32);

static inline void set_x(f32 value) { sprite_file_find_group(field_menu_sprites3, 0x52)->x_14 = value; }
static inline void set_y(f32 value) { sprite_file_find_group(field_menu_sprites3, 0x52)->y_18 = value; }
static inline void draw_icon(Object *self, s32 x, s32 y) {
    Resource *resource;
    set_x(x);
    set_y(y);
    resource = sprite_file_find_group(field_menu_sprites3, 0x52);
    sprite_group_emit_menu_fourth(resource, 0, 0, lbl_8034B578 + self->scale_74, lbl_8034B580, lbl_8034B584, lbl_8034B584);
}

void sequence_panel_draw_item_page(Object *self) {
    s16 x;
    s16 y;
    s16 i;
    s16 start;
    f32 saved;
    s16 count;
    Sequence *sequence;
    Table *table;
    s32 row;

    x = self->x_2C;
    y = self->y_30;
    table = field_menu_root->context_24->table_00;
    sequence = self->sub_BC->sequence_08;
    saved = text_style_get_depth();
    text_style_set_depth(lbl_8034B578 + self->scale_74);
    text_colour_stack_push();
    text_style_set_colour(0xFF201008);
    count = sequence->count_00 + 1;
    start = table->page_44 * 12;
    if (count > 1) {
        for (i = start; i < start + 12; i++) {
            if (i >= count) break;
            if (i == count - 1) {
                row = y + 12 + (i - start) * 24;
                text_queue_at_position(x + 2, row, sequence_panel_draw_item_page_text1);
                text_add_debug_line(x + 0xB4, row, sequence_panel_draw_item_page_number_format, field_menu_gold_found());
                draw_icon(self, x + 0xFE, row);
            } else {
                s16 code = sequence->items_02[i].code_02;
                void *name = item_data_row(sequence->items_02[i].id_00);
                row = y + 12 + (i - start) * 24;
                text_queue_at_position(x + 2, row, name);
                text_add_debug_line(x + 0xA8, row, sequence_panel_draw_counters_number_format, code);
            }
        }
    } else {
        text_queue_at_position(x + 2, y + 12, sequence_panel_draw_item_page_text2);
        text_queue_at_position(x + 2, y + 36, sequence_panel_draw_item_page_text1);
        text_add_debug_line(x + 0xB4, y + 36, sequence_panel_draw_item_page_number_format, field_menu_gold_found());
        draw_icon(self, x + 0xFE, y + 36);
    }
    text_add_debug_line(x + 0x90, y + 0x12D, sequence_panel_draw_counters_number_format, vm_exploration_count_stub(sequence));
    draw_icon(self, x + 0xFE, y + 0x12D);
    text_colour_stack_pop(1);
    text_style_set_depth(saved);
}
