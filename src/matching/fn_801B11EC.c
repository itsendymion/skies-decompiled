typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct Payload24 {
    u8 mode_00;
} Payload24;

typedef struct Payload28 {
    f32 scale_00;
    f32 x_04;
    f32 y_08;
    f32 target_x_0C;
    f32 target_y_10;
    u8 pad_14[0x20];
    f32 field_34;
    f32 field_38;
    u8 pad_3C[0x16];
    u16 display_mode_52;
    u16 variant_54;
    u8 pad_56[0x16];
} Payload28;

typedef struct Task {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    Payload24 *payload_24;
    Payload28 *payload_28;
    void *field_2C;
} Task;

typedef struct StateA {
    s16 id;
    s16 category;
    s16 value_04;
    s16 values[7];
} StateA;

typedef struct StateB {
    s16 id;
    s16 category;
    s16 field_04;
    s16 field_06;
    s16 field_08;
    s16 field_0A;
    s16 field_0C;
    s16 field_0E;
    s16 field_10;
    s16 field_12;
    s16 field_14;
    s16 field_16;
} StateB;

/* 0x14-byte positioned menu item (menu_sprites_draw_run / menu_sprites_draw_placed_list records). */
typedef struct MenuItem {
    u16 table;
    u16 index;
    f32 x;
    f32 y;
    f32 z;
    u16 slot;
    u16 flags;
} MenuItem;

typedef struct MenuItemList {
    const MenuItem *items;
    s32 count;
} MenuItemList;

/* menu_panel_draw_anchor_marker's 0x10-byte entry. */
typedef struct MenuItemGroup {
    const MenuItem *items;
    u16 count;
    u16 field_06;
    s32 field_08;
    s32 field_0C;
} MenuItemGroup;

typedef struct Position {
    f32 x;
    f32 y;
} Position;

extern s32 reset_in_progress;
/* Menu TU .rodata pool (retail shop_panel_constants..0x802B8EF0): item layouts, item
 * lists, id tables, texts, stat positions and columns.  The code addresses the
 * tables as offsets from the pool base (r31 + 0xCE8/0x2434/0x24A4/0x24B4), so
 * every object is defined here in retail order; the contents are extracted
 * game data generated from the local retail image
 * (the data-header generator). */
#include "generated/menu_rodata.h"
static const u16 menu_ids_0000[38] = MENU_IDS_0000;
static const MenuItem menu_items_004C[7] = MENU_ITEMS_004C;
static const u16 menu_ids_00D8[8] = MENU_IDS_00D8;
static const u16 menu_ids_00E8[6] = MENU_IDS_00E8;
static const MenuItem menu_items_00F4[4] = MENU_ITEMS_00F4;
static const MenuItem menu_items_0144[4] = MENU_ITEMS_0144;
static const MenuItem menu_items_0194[4] = MENU_ITEMS_0194;
static const MenuItem menu_items_01E4[4] = MENU_ITEMS_01E4;
static const MenuItem menu_items_0234[4] = MENU_ITEMS_0234;
static const MenuItem menu_items_0284[4] = MENU_ITEMS_0284;
static const MenuItem menu_items_02D4[4] = MENU_ITEMS_02D4;
static const MenuItem menu_items_0324[4] = MENU_ITEMS_0324;
static const MenuItem menu_items_0374[1] = MENU_ITEMS_0374;
static const MenuItemList menu_lists_0388[6] = MENU_LISTS_0388;
static const MenuItem menu_items_03B8[2] = MENU_ITEMS_03B8;
static const MenuItem menu_items_03E0[4] = MENU_ITEMS_03E0;
static const MenuItem menu_items_0430[8] = MENU_ITEMS_0430;
static const MenuItem menu_items_04D0[4] = MENU_ITEMS_04D0;
static const MenuItem menu_items_0520[10] = MENU_ITEMS_0520;
static const MenuItem menu_items_05E8[6] = MENU_ITEMS_05E8;
static const MenuItem menu_items_0660[7] = MENU_ITEMS_0660;
static const MenuItem menu_items_06EC[3] = MENU_ITEMS_06EC;
static const MenuItem menu_items_0728[2] = MENU_ITEMS_0728;
static const MenuItem menu_items_0750[1] = MENU_ITEMS_0750;
static const MenuItemList menu_lists_0764[4] = MENU_LISTS_0764;
static const MenuItem menu_items_0784[7] = MENU_ITEMS_0784;
static const MenuItem menu_items_0810[2] = MENU_ITEMS_0810;
static const MenuItem menu_items_0838[2] = MENU_ITEMS_0838;
static const MenuItem menu_items_0860[2] = MENU_ITEMS_0860;
static const MenuItem menu_items_0888[2] = MENU_ITEMS_0888;
static const MenuItem menu_items_08B0[2] = MENU_ITEMS_08B0;
static const MenuItem menu_items_08D8[1] = MENU_ITEMS_08D8;
static const MenuItemList menu_lists_08EC[5] = MENU_LISTS_08EC;
static const MenuItem menu_items_0914[2] = MENU_ITEMS_0914;
static const MenuItem menu_items_093C[2] = MENU_ITEMS_093C;
static const MenuItem menu_items_0964[2] = MENU_ITEMS_0964;
static const MenuItemGroup menu_groups_098C[5] = MENU_GROUPS_098C;
static const MenuItem menu_items_09DC[4] = MENU_ITEMS_09DC;
static const MenuItem menu_items_0A2C[11] = MENU_ITEMS_0A2C;
static const MenuItem menu_items_0B08[8] = MENU_ITEMS_0B08;
static const MenuItem menu_items_0BA8[8] = MENU_ITEMS_0BA8;
static const MenuItem menu_items_0C48[8] = MENU_ITEMS_0C48;
static const MenuItemList menu_lists_0CE8[4] = MENU_LISTS_0CE8;
static const MenuItem menu_items_0D08[4] = MENU_ITEMS_0D08;
static const MenuItem menu_items_0D58[3] = MENU_ITEMS_0D58;
static const MenuItem menu_items_0D94[1] = MENU_ITEMS_0D94;
static const MenuItem menu_items_0DA8[3] = MENU_ITEMS_0DA8;
static const MenuItem menu_items_0DE4[7] = MENU_ITEMS_0DE4;
static const char menu_text_E70[] = MENU_TEXT_E70;
static const MenuItemList menu_lists_0E7C[7] = MENU_LISTS_0E7C;
static const MenuItem menu_items_0EB4[7] = MENU_ITEMS_0EB4;
static const MenuItem menu_items_0F40[7] = MENU_ITEMS_0F40;
static const MenuItemList menu_lists_0FCC[2] = MENU_LISTS_0FCC;
static const MenuItem menu_items_0FDC[3] = MENU_ITEMS_0FDC;
static const MenuItem menu_items_1018[2] = MENU_ITEMS_1018;
static const MenuItem menu_items_1040[2] = MENU_ITEMS_1040;
static const MenuItem menu_items_1068[2] = MENU_ITEMS_1068;
static const MenuItem menu_items_1090[2] = MENU_ITEMS_1090;
static const MenuItem menu_items_10B8[2] = MENU_ITEMS_10B8;
static const MenuItem menu_items_10E0[2] = MENU_ITEMS_10E0;
static const MenuItemList menu_lists_1108[6] = MENU_LISTS_1108;
static const MenuItem menu_items_1138[1] = MENU_ITEMS_1138;
static const MenuItemList menu_lists_114C[6] = MENU_LISTS_114C;
static const MenuItemList menu_lists_117C[6] = MENU_LISTS_117C;
static const MenuItem menu_items_11AC[3] = MENU_ITEMS_11AC;
static const MenuItem menu_items_11E8[1] = MENU_ITEMS_11E8;
static const MenuItem menu_items_11FC[4] = MENU_ITEMS_11FC;
static const char menu_text_124C[] = MENU_TEXT_124C;
static const char menu_text_1268[] = MENU_TEXT_1268;
static const char menu_text_1280[] = MENU_TEXT_1280;
static const char menu_text_1290[] = MENU_TEXT_1290;
static const char menu_text_12A4[] = MENU_TEXT_12A4;
static const char menu_text_12B8[] = MENU_TEXT_12B8;
static const char menu_text_12D0[] = MENU_TEXT_12D0;
static const char menu_text_12E8[] = MENU_TEXT_12E8;
static const char menu_text_12FC[] = MENU_TEXT_12FC;
static const char menu_text_132C[] = MENU_TEXT_132C;
static const char menu_text_1358[] = MENU_TEXT_1358;
static const char menu_text_1388[] = MENU_TEXT_1388;
static const char menu_text_13B8[] = MENU_TEXT_13B8;
static const char menu_text_13E8[] = MENU_TEXT_13E8;
static const char menu_text_141C[] = MENU_TEXT_141C;
static const char menu_text_144C[] = MENU_TEXT_144C;
static const char menu_text_1478[] = MENU_TEXT_1478;
static const char menu_text_1570[] = MENU_TEXT_1570;
static const char menu_text_165C[] = MENU_TEXT_165C;
static const char menu_text_1754[] = MENU_TEXT_1754;
static const char menu_text_184C[] = MENU_TEXT_184C;
static const char menu_text_1944[] = MENU_TEXT_1944;
static const char menu_text_1A1C[] = MENU_TEXT_1A1C;
static const char menu_text_1B10[] = MENU_TEXT_1B10;
static const char menu_text_1C00[] = MENU_TEXT_1C00;
static const char menu_text_1CF4[] = MENU_TEXT_1CF4;
static const char menu_text_1DF0[] = MENU_TEXT_1DF0;
static const char menu_text_1ECC[] = MENU_TEXT_1ECC;
static const char menu_text_1FA8[] = MENU_TEXT_1FA8;
static const char menu_text_20A4[] = MENU_TEXT_20A4;
static const char menu_text_2198[] = MENU_TEXT_2198;
static const char menu_text_228C[] = MENU_TEXT_228C;
static const char menu_text_2344[] = MENU_TEXT_2344;
static const char menu_text_2350[] = MENU_TEXT_2350;
static const char menu_text_235C[] = MENU_TEXT_235C;
static const char menu_text_2368[] = MENU_TEXT_2368;
static const char menu_text_237C[] = MENU_TEXT_237C;
static const char menu_text_2390[] = MENU_TEXT_2390;
static const char menu_text_23A4[] = MENU_TEXT_23A4;
static const char menu_text_23B4[] = MENU_TEXT_23B4;
static const char menu_text_23C8[] = MENU_TEXT_23C8;
static const char menu_text_23D8[] = MENU_TEXT_23D8;
static const char menu_text_23E8[] = MENU_TEXT_23E8;
static const char menu_text_23F8[] = MENU_TEXT_23F8;
static const char menu_text_2408[] = MENU_TEXT_2408;
static const u32 menu_colors_241C[6] = MENU_COLORS_241C;
static const Position stat_positions_2434[14] = STAT_POSITIONS_2434;
static const s16 stat_columns_24A4[2][4] = STAT_COLUMNS_24A4;
static const s16 stat_columns_24B4[2][4] = STAT_COLUMNS_24B4;
static const f32 menu_depths_24C4[5] = MENU_DEPTHS_24C4;

extern u8 menu_resource_root[];
extern void *shop_screen_task;
__declspec(section ".sdata2") extern char shop_draw_item_list_page_text[];
extern const f32 lbl_8034B898;
extern const f32 lbl_8034B8B4;
extern const f32 lbl_8034B910;
extern const f32 lbl_8034B93C;
extern const f32 lbl_8034B948;
extern const f32 lbl_8034B95C;
extern const f32 lbl_8034B98C;

extern void panel_record_step(Payload28 *payload);
extern f32 text_style_get_depth(void);
extern void text_colour_stack_push(void);
extern void text_style_set_colour(s32 color);
extern s32 menu_sprites_draw_run(void *entries, const MenuItem *items, s32 count, void *origin,
                         f32 depth, f32 scale_x, f32 scale_y);
extern void text_style_set_depth(f32 value);
extern s32 shop_transaction_cursor_item(void *root);
extern s32 item_category(s32 id);
extern s32 shop_fill_equipment_stats(StateA *state, s32 id);
extern s32 shop_fill_ship_part_stats(StateB *state, s32 id);
extern void menu_draw_item_icon(Payload28 *payload, f32 *position, s32 id, s32 mode,
                        s32 dx, s32 dy, f32 alpha);
extern void *item_data_row(s16 id);
extern void text_queue_at_position(s32 x, s32 y, void *value);
extern s32 inventory_owned_count(s32 id);
extern void text_queue_number(s16 x, s32 y, s32 value, u32 flags);
extern void menu_draw_mode_number(s32 value, u32 flags, f32 x, f32 y);
extern void text_colour_stack_pop(s32 value);
extern void panel_record_empty_stub(Task *task);

static inline void put_text(void *text, Payload28 *payload, f32 dx, f32 dy)
{
    text_queue_at_position((s32)(dx + payload->x_04), (s32)(dy + payload->y_08), text);
}

static inline void draw_header(Task *task, s16 id)
{
    /* The header passes the converted int unnarrowed (retail has no extsh
     * here), so this site calls through an unprototyped declaration; the
     * stat rows use the file-scope s16 prototype (as shop_draw_ship_part_stats does). */
    extern void text_queue_number();

    menu_draw_item_icon(task->payload_28, &task->payload_28->x_04, id,
                -1, 8, 6, 1.0f);
    if (id != -1) {
        put_text(item_data_row(id), task->payload_28, lbl_8034B98C, lbl_8034B93C);
    }
    put_text(shop_draw_item_list_page_text, task->payload_28, lbl_8034B95C, lbl_8034B93C);
    text_queue_number((s32)(lbl_8034B898 + (lbl_8034B95C + task->payload_28->x_04)),
                (s32)(lbl_8034B93C + task->payload_28->y_08),
                (s8)inventory_owned_count(id), 0xC002);
}

static inline void draw_value(StateA *state, s32 i, f32 bx, f32 by)
{
    const Position *p = &stat_positions_2434[i + 7];
    menu_draw_mode_number(state->values[i], 0xC004, bx + p->x, by + p->y);
}

void shop_item_detail_panel(Task *task)
{
    f32 base_x;
    StateA state_a;
    StateB state_b;
    f32 base_y;
    f32 saved;
    s16 id;
    Payload28 *payload;

    if (reset_in_progress != 0) {
        task->state_19 = 0xFF;
    }

    switch (task->state_19) {
    case 0:
    case 1:
    case 0xFE:
        if (task->payload_24->mode_00 == 1) {
            break;
        }
        panel_record_step(task->payload_28);
        saved = text_style_get_depth();
        text_colour_stack_push();
        text_style_set_colour(0xFF201008);
        menu_sprites_draw_run(menu_resource_root + 8,
                    menu_lists_0CE8[task->payload_28->display_mode_52].items,
                    menu_lists_0CE8[task->payload_28->display_mode_52].count,
                    &task->payload_28->x_04, task->payload_28->scale_00,
                    1.0f, 1.0f);
        text_style_set_depth(lbl_8034B8B4 + task->payload_28->scale_00);
        id = (s16)shop_transaction_cursor_item(shop_screen_task);
        switch (item_category(id)) {
        case 4:
            break;
        case 0:
        case 1:
        case 2:
        case 3:
        case 7:
            shop_fill_equipment_stats(&state_a, id);
            break;
        case 5:
        case 6:
            shop_fill_ship_part_stats(&state_b, id);
            break;
        }
        text_style_set_colour(0xFF201008);

        switch (task->payload_28->display_mode_52) {
        case 0:
            draw_header(task, id);
            payload = task->payload_28;
            base_y = lbl_8034B948 + payload->y_08;
            base_x = payload->x_04 - lbl_8034B910;
            draw_value(&state_a, 0, base_x, base_y);
            draw_value(&state_a, 1, base_x, base_y);
            draw_value(&state_a, 2, base_x, base_y);
            draw_value(&state_a, 3, base_x, base_y);
            draw_value(&state_a, 4, base_x, base_y);
            draw_value(&state_a, 5, base_x, base_y);
            draw_value(&state_a, 6, base_x, base_y);
            break;
        case 2:
            draw_header(task, id);
            {
                s32 y;
                s16 x;

                payload = task->payload_28;
                y = lbl_8034B948 + payload->y_08;
                x = payload->x_04 - lbl_8034B910;
                text_queue_number(x + stat_columns_24A4[1][0], y, state_b.field_06, 0xC004);
                text_queue_number(x + stat_columns_24A4[1][1], y, state_b.field_0C, 0xC004);
                text_queue_number(x + stat_columns_24A4[1][2], y, state_b.field_10, 0xC004);
                text_queue_number(x + stat_columns_24A4[1][3], y, state_b.field_12, 0xC001);
            }
            break;
        case 1:
            draw_header(task, id);
            {
                s32 y;
                s16 x;

                payload = task->payload_28;
                y = lbl_8034B948 + payload->y_08;
                x = payload->x_04 - lbl_8034B910;
                text_queue_number(x + stat_columns_24B4[1][0], y, state_b.field_08, 0xC004);
                text_queue_number(x + stat_columns_24B4[1][1], y, state_b.field_0A, 0xC004);
                text_queue_number(x + stat_columns_24B4[1][2], y, state_b.field_0E, 0xC004);
                text_queue_number(x + stat_columns_24B4[1][3], y, state_b.field_14, 0xC004);
            }
            break;
        case 3:
            draw_header(task, id);
            break;
        }
        text_colour_stack_pop(1);
        text_style_set_depth(saved);
        break;
    case 0xFF:
        panel_record_empty_stub(task);
        task->flags_18 |= 0x40;
        break;
    }
}
