typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct ShopDrawOptionListPanelPayload24 {
    u8 mode;
} ShopDrawOptionListPanelPayload24;

typedef struct ShopDrawOptionListPanelPayload28 {
    f32 field_00;
    u8 pad_04[0x20];
    f32 field_24;
    f32 field_28;
    f32 field_2c;
    u8 pad_30[4];
    f32 field_34;
    f32 field_38;
} ShopDrawOptionListPanelPayload28;

typedef struct ShopDrawOptionListPanelPayload30 {
    u8 pad_00[0x18];
    u16 field_18;
} ShopDrawOptionListPanelPayload30;

typedef struct ShopDrawOptionListPanelPayload38 {
    f32 field_00;
    f32 field_04;
    u16 field_08;
} ShopDrawOptionListPanelPayload38;

typedef struct ShopDrawOptionListPanelTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1a[0x0a];
    ShopDrawOptionListPanelPayload24 *payload_24;
    ShopDrawOptionListPanelPayload28 *payload_28;
    u8 pad_2c[4];
    ShopDrawOptionListPanelPayload30 *payload_30;
    u8 pad_34[4];
    ShopDrawOptionListPanelPayload38 *payload_38;
} ShopDrawOptionListPanelTask;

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

/* Menu TU .rodata pool (retail shop_panel_constants..0x802B8EF0): item layouts, item
 * lists, id tables, texts, stat positions and columns.  The code addresses the
 * tables as offsets from the pool base (r31 + 0xFDC/0x1108/0x1138), so every
 * object is defined here in retail order; the contents are extracted game data
 * generated from the local retail image (the data-header generator). */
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

extern char menu_resource_root[];
extern void *shop_panel_texts[];

extern void panel_record_step(ShopDrawOptionListPanelPayload28 *payload);
extern void panel_record_update_corners(ShopDrawOptionListPanelPayload28 *payload);
extern f32 text_style_get_depth(void);
extern void text_colour_stack_push(void);
extern void text_style_set_colour(s32 color);
extern s32 menu_sprites_draw_run(void *entries, const MenuItem *items, s32 count, f32 *origin,
                       f32 depth, f32 scale_x, f32 scale_y);
extern s8 moon_stones_owned_mask(void);
extern void text_queue_at_position(s32 x, s32 y, void *text);
extern void menu_panel_draw_anchor_marker(ShopDrawOptionListPanelTask *task);
extern void text_colour_stack_pop(s32 amount);
extern void text_style_set_depth(f32 value);
extern void panel_record_empty_stub(ShopDrawOptionListPanelTask *task);

static inline f32 entry_row(ShopDrawOptionListPanelTask *self, ShopDrawOptionListPanelPayload28 *payload, u32 index) {
    if (index == self->payload_30->field_18) {
        return payload->field_34;
    }
    return payload->field_34 - 0.5f;
}

/* Option list panel: draws the header items, then each of the six option lists
 * whose bit is set in moon_stones_owned_mask's mask (unselected rows at field_34 - 0.5).
 * No visible list draws a notice text; two or more place the row cursor. */
void shop_draw_option_list_panel(ShopDrawOptionListPanelTask *self) {
    f32 saved;
    const MenuItemList *entry;
    u32 index;
    u32 count;
    s32 mask;

    switch (self->state_19) {
    case 0:
    case 0xfe:
        if (self->payload_24->mode == 1) {
            break;
        }
        panel_record_step(self->payload_28);
        panel_record_update_corners(self->payload_28);
        saved = text_style_get_depth();
        text_colour_stack_push();
        text_style_set_colour(0xff201008);
        menu_sprites_draw_run(menu_resource_root + 8, menu_items_0FDC, 2, &self->payload_28->field_24,
                    self->payload_28->field_00, self->payload_28->field_34, 1.0f);

        mask = moon_stones_owned_mask();
        entry = menu_lists_1108;
        index = count = 0;
        /* retail 801B0C58: addi r28,r31,0x1108; slwi r0,r26,3; add r28,r28,r0 */
        entry += index;
        do {
            if (mask & (1 << index)) {
                menu_sprites_draw_run(menu_resource_root + 8, entry->items, entry->count,
                            &self->payload_28->field_24, self->payload_28->field_00,
                            entry_row(self, self->payload_28, index),
                            self->payload_28->field_38);
                count++;
            }
            entry++;
        } while (++index < 6);

        if (count == 0) {
            text_queue_at_position((s32)(24.0f + (8.0f + self->payload_28->field_24)),
                        (s32)(17.0f + self->payload_28->field_28),
                        shop_panel_texts[8]);
        } else if (count >= 2) {
            self->payload_38->field_08 = 3;
            self->payload_38->field_00 =
                self->payload_28->field_24 + (f32)(self->payload_30->field_18 * 0x30);
            self->payload_38->field_04 = self->payload_28->field_28;
            menu_panel_draw_anchor_marker(self);
        }

        menu_sprites_draw_run(menu_resource_root + 8, menu_items_1138, 1, &self->payload_28->field_2c,
                    self->payload_28->field_00, 1.0f, 1.0f);
        text_colour_stack_pop(1);
        text_style_set_depth(saved);
        break;
    case 0xff:
        panel_record_empty_stub(self);
        self->flags_18 |= 0x40;
        break;
    }
}
