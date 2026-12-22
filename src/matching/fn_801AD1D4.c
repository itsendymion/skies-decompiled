typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct ShopDrawEquipmentComparisonStats {
    s16 id;
    s16 category;
    s16 element;
    s16 values[8];
    s16 tail;
} ShopDrawEquipmentComparisonStats;

typedef struct ShopDrawEquipmentComparisonMemberBlock {
    ShopDrawEquipmentComparisonStats stats;
    u32 colors[7];
} ShopDrawEquipmentComparisonMemberBlock;

typedef struct ShopDrawEquipmentComparisonMember {
    u8 pad_00[0x04];
    ShopDrawEquipmentComparisonStats equip[2];
    ShopDrawEquipmentComparisonMemberBlock blocks[2];
} ShopDrawEquipmentComparisonMember;

typedef struct ShopDrawEquipmentComparisonShipBlock {
    ShopDrawEquipmentComparisonStats stats;
    u32 colors[8];
    u8 pad_38[0x04];
} ShopDrawEquipmentComparisonShipBlock;

typedef struct ShopDrawEquipmentComparisonShip {
    ShopDrawEquipmentComparisonShipBlock blocks[2];
    ShopDrawEquipmentComparisonStats equip[2];
} ShopDrawEquipmentComparisonShip;

typedef struct ShopDrawEquipmentComparisonRoster {
    ShopDrawEquipmentComparisonMember members[4];
    ShopDrawEquipmentComparisonShip ships[1];
} ShopDrawEquipmentComparisonRoster;

typedef struct ShopDrawEquipmentComparisonNameEntry {
    char *name;
    u8 pad_04[0x20];
} ShopDrawEquipmentComparisonNameEntry;

typedef struct ShopDrawEquipmentComparisonInfo {
    u8 pad_00[0x0c];
    u8 flags[0x2c];
    ShopDrawEquipmentComparisonNameEntry entries[5];
} ShopDrawEquipmentComparisonInfo;

typedef struct ShopDrawEquipmentComparisonManager {
    u8 pad_00[0x24];
    ShopDrawEquipmentComparisonInfo *info;
    ShopDrawEquipmentComparisonRoster *roster;
} ShopDrawEquipmentComparisonManager;

typedef struct ShopDrawEquipmentComparisonPayload24 {
    u8 pad_00[0x08];
    u32 blink_08;
    u32 timer_0c;
    u32 compare_10;
} ShopDrawEquipmentComparisonPayload24;

typedef struct ShopDrawEquipmentComparisonPayload28 {
    f32 field_00;
    f32 x_04;
    f32 y_08;
    u8 pad_0c[0x18];
    f32 cursor_24;
    f32 cursor_28;
    u8 pad_2c[0x28];
    u16 page_54;
    u16 member_56;
} ShopDrawEquipmentComparisonPayload28;

typedef struct ShopDrawEquipmentComparisonPayload2C {
    u8 pad_00[0x04];
    f32 x_04;
    f32 y_08;
    u8 pad_0c[0x28];
    f32 alpha_34;
} ShopDrawEquipmentComparisonPayload2C;

typedef struct ShopDrawEquipmentComparisonTask {
    u8 pad_00[0x24];
    ShopDrawEquipmentComparisonPayload24 *payload_24;
    ShopDrawEquipmentComparisonPayload28 *payload_28;
    ShopDrawEquipmentComparisonPayload2C *payload_2c;
} ShopDrawEquipmentComparisonTask;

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

extern char *shop_panel_texts[];
extern char menu_resource_root[];
extern ShopDrawEquipmentComparisonManager *shop_screen_task;
extern const f32 lbl_8034B878;
extern const f32 lbl_8034B8B4;
extern const f32 lbl_8034B8E8;
extern const f32 lbl_8034B904;
extern const f32 lbl_8034B908;
extern const f32 lbl_8034B90C;
extern const f32 lbl_8034B910;
extern char stat_decrease_mark[2];
extern char stat_increase_mark[2];
extern const f32 lbl_8034B91C;
extern const f32 lbl_8034B920;
extern const f32 lbl_8034B924;

extern void text_style_set_depth(f32 value);
extern void text_style_set_colour(s32 color);
extern void text_colour_stack_pop(s32 amount);
extern void text_colour_stack_push(void);
extern void *text_queue_at_position(s16 x, s16 y, const char *text);
extern void *text_queue_number(s16 x, s16 y, u32 value, u32 packed);
/* Parameter order: the menu_draw_mode_number body matches retail with either order of its
 * int and float parameters (their registers do not depend on position), and so does
 * shop_item_detail_panel; only the floats-first order reproduces this caller's argument set-up
 * (`lis r3,1; subi r4,r3,..` after the offset loads), so the declaration uses it. */
extern void menu_draw_mode_number(f32 x, f32 y, s32 value, u32 format);
extern char *item_data_row_or_blank(s16 id);
extern void menu_draw_item_icon(void *context, f32 *xy, s32 id, s32 color, s32 dx, s32 dy, f32 alpha);
extern s32 menu_sprites_draw_run(void *entries, const void *items, s32 count, f32 *origin,
                       f32 depth, f32 scale_x, f32 scale_y);

/* Menu TU .rodata pool (retail shop_panel_constants..0x802B8EF0): item layouts, item
 * lists, id tables, texts, stat positions and columns.  The code addresses the
 * tables as offsets from the pool base (r31 + 0xCE8/0x2434/0x24A4/0x24B4), so
 * every object is defined here in retail order; the contents are extracted
 * game data generated from the local retail image
 * (the data-header generator).  The cursor frames (0x728, two items) and the
 * arrow frame (0x750, one item) are separate objects: retail addresses both from
 * the pool base. */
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


/* Draws a stat value in its comparison colour. */
static inline void DrawTintedStat(f32 x, f32 y, s32 value, u32 color)
{
    text_style_set_colour(color);
    menu_draw_mode_number(x, y, value, 0xc004);
}

/* Draws a plain number in its comparison colour. */
static inline void DrawTintedNumber(s16 x, s16 y, s32 value, u32 color)
{
    text_style_set_colour(color);
    text_queue_number(x, y, value, 0xc001);
}

/* Draws a member stat row: all seven values at the lower offset row. */
static inline void DrawMemberStats(const ShopDrawEquipmentComparisonStats *stats, f32 x, f32 y)
{
    menu_draw_mode_number(x + stat_positions_2434[7].x, y + stat_positions_2434[7].y, stats->values[0], 0xc004);
    menu_draw_mode_number(x + stat_positions_2434[8].x, y + stat_positions_2434[8].y, stats->values[1], 0xc004);
    menu_draw_mode_number(x + stat_positions_2434[9].x, y + stat_positions_2434[9].y, stats->values[2], 0xc004);
    menu_draw_mode_number(x + stat_positions_2434[10].x, y + stat_positions_2434[10].y, stats->values[3], 0xc004);
    menu_draw_mode_number(x + stat_positions_2434[11].x, y + stat_positions_2434[11].y, stats->values[4], 0xc004);
    menu_draw_mode_number(x + stat_positions_2434[12].x, y + stat_positions_2434[12].y, stats->values[5], 0xc004);
    menu_draw_mode_number(x + stat_positions_2434[13].x, y + stat_positions_2434[13].y, stats->values[6], 0xc004);
}

/* Draws the seven stat values of one block tinted by the other block's colours. */
static inline void DrawMemberTinted(const ShopDrawEquipmentComparisonMember *member, s32 shown, s32 tint, s16 x, s16 y)
{
    DrawTintedStat(x + stat_positions_2434[7].x, y + stat_positions_2434[7].y, member->blocks[shown].stats.values[0], member->blocks[tint].colors[0]);
    DrawTintedStat(x + stat_positions_2434[8].x, y + stat_positions_2434[8].y, member->blocks[shown].stats.values[1], member->blocks[tint].colors[1]);
    DrawTintedStat(x + stat_positions_2434[9].x, y + stat_positions_2434[9].y, member->blocks[shown].stats.values[2], member->blocks[tint].colors[2]);
    DrawTintedStat(x + stat_positions_2434[10].x, y + stat_positions_2434[10].y, member->blocks[shown].stats.values[3], member->blocks[tint].colors[3]);
    DrawTintedStat(x + stat_positions_2434[11].x, y + stat_positions_2434[11].y, member->blocks[shown].stats.values[4], member->blocks[tint].colors[4]);
    DrawTintedStat(x + stat_positions_2434[12].x, y + stat_positions_2434[12].y, member->blocks[shown].stats.values[5], member->blocks[tint].colors[5]);
    DrawTintedStat(x + stat_positions_2434[13].x, y + stat_positions_2434[13].y, member->blocks[shown].stats.values[6], member->blocks[tint].colors[6]);
    text_style_set_colour(0xff201008);
}

/* Draws one signed stat difference ("+n" green, "-n" red); a zero difference is skipped. */
static inline void DrawStatDiff(s16 ix, s16 iy, s16 value)
{
    if (value != 0) {
        if (value < 0) {
            text_style_set_colour(0xffa00000);
            text_queue_at_position(ix, iy, stat_decrease_mark);
            text_queue_number(ix, iy, (u16)-value, 0xc004);
        } else {
            text_style_set_colour(0xff00a000);
            text_queue_at_position(ix, iy, stat_increase_mark);
            text_queue_number(ix, iy, value, 0xc004);
        }
    }
}

/* Draws the seven stat differences of a member comparison. */
static inline void DrawMemberDiffs(s16 *diffs, s16 x, s16 y)
{
    s16 k;

    text_colour_stack_push();
    for (k = 0; k < 7; k++) {
        DrawStatDiff(x + stat_positions_2434[k + 7].x, y + stat_positions_2434[k + 7].y, diffs[k]);
    }
    text_colour_stack_pop(1);
}

/* Ship stat row: values 1, 2, 4 and 7 in the ship column layout. */
static inline void DrawShipStats(const ShopDrawEquipmentComparisonStats *stats, s16 x, s16 y)
{
    text_queue_number(x + stat_columns_24B4[1][0], y, stats->values[1], 0xc004);
    text_queue_number(x + stat_columns_24B4[1][1], y, stats->values[2], 0xc004);
    text_queue_number(x + stat_columns_24B4[1][2], y, stats->values[4], 0xc004);
    text_queue_number(x + stat_columns_24B4[1][3], y, stats->values[7], 0xc004);
}

/* Ship equipment row: values 0, 3, 5 and 6 in the equipment column layout. */
static inline void DrawShipEquipStats(const ShopDrawEquipmentComparisonStats *stats, s16 x, s16 y)
{
    text_queue_number(x + stat_columns_24A4[1][0], y, stats->values[0], 0xc004);
    text_queue_number(x + stat_columns_24A4[1][1], y, stats->values[3], 0xc004);
    text_queue_number(x + stat_columns_24A4[1][2], y, stats->values[5], 0xc004);
    text_queue_number(x + stat_columns_24A4[1][3], y, stats->values[6], 0xc001);
}

/* Draws a ship stat row tinted by the other block's colours. */
static inline void DrawShipTinted(const ShopDrawEquipmentComparisonShip *ship, s32 shown, s32 tint, s16 x, s16 y)
{
    DrawTintedStat(x + stat_columns_24B4[1][0], y, ship->blocks[shown].stats.values[1], ship->blocks[tint].colors[1]);
    DrawTintedStat(x + stat_columns_24B4[1][1], y, ship->blocks[shown].stats.values[2], ship->blocks[tint].colors[2]);
    DrawTintedStat(x + stat_columns_24B4[1][2], y, ship->blocks[shown].stats.values[4], ship->blocks[tint].colors[4]);
    DrawTintedStat(x + stat_columns_24B4[1][3], y, ship->blocks[shown].stats.values[7], ship->blocks[tint].colors[7]);
}

/* Draws the second equipment row tinted by the first block's colours. */
static inline void DrawShipEquipTinted(const ShopDrawEquipmentComparisonShip *ship, s16 x, s16 y)
{
    DrawTintedStat(x + stat_columns_24A4[1][0], y, ship->equip[1].values[0], ship->blocks[0].colors[0]);
    DrawTintedStat(x + stat_columns_24A4[1][1], y, ship->equip[1].values[3], ship->blocks[0].colors[3]);
    DrawTintedStat(x + stat_columns_24A4[1][2], y, ship->equip[1].values[5], ship->blocks[0].colors[5]);
    DrawTintedNumber(x + stat_columns_24A4[1][3], y, ship->equip[1].values[6], ship->blocks[0].colors[6]);
}

/* Blinking selection cursor shared by the pages that accept input. */
static inline void DrawCursor(ShopDrawEquipmentComparisonTask *self)
{
    f32 arrow[2];

    menu_sprites_draw_run(menu_resource_root + 8, menu_items_0728, 2, &self->payload_28->cursor_24,
                lbl_8034B91C, 1.0f, 1.0f);
    if (self->payload_24->timer_0c <= 24) {
        arrow[0] = self->payload_28->cursor_24;
        arrow[1] = self->payload_28->cursor_28 + self->payload_24->blink_08;
        menu_sprites_draw_run(menu_resource_root + 8, menu_items_0750, 1, arrow, lbl_8034B91C, 1.0f, 1.0f);
    }
    self->payload_24->timer_0c++;
    if (self->payload_24->timer_0c >= 30) {
        self->payload_24->timer_0c = 0;
    }
    self->payload_24->blink_08 = self->payload_24->timer_0c >> 1;
}

void shop_draw_equipment_comparison(ShopDrawEquipmentComparisonTask *self)
{
    s16 diffs0[7];
    s16 diffs1[7];
    ShopDrawEquipmentComparisonPayload2C *p2c;
    ShopDrawEquipmentComparisonMember *member;
    ShopDrawEquipmentComparisonShip *ships;
    ShopDrawEquipmentComparisonShip *ship;
    s16 x;
    s16 y;
    s16 sy;

    text_style_set_depth(lbl_8034B8B4 + self->payload_28->field_00);

    switch (self->payload_28->page_54) {
    case 0:
        text_style_set_colour(0xff201008);
        text_queue_at_position(lbl_8034B904 + self->payload_28->x_04, lbl_8034B908 + self->payload_28->y_08,
                    shop_screen_task->info->entries[self->payload_28->member_56].name);
        if (shop_screen_task->info->flags[self->payload_28->member_56] == 0) {
            DrawMemberStats(&shop_screen_task->roster->members[self->payload_28->member_56].blocks[0].stats,
                            self->payload_28->x_04 - lbl_8034B910, lbl_8034B90C + self->payload_28->y_08);
        } else if (self->payload_24->compare_10 == 1) {
            member = &shop_screen_task->roster->members[self->payload_28->member_56];
            DrawMemberTinted(member, 0, 1,
                             self->payload_28->x_04 - lbl_8034B910,
                             lbl_8034B90C + self->payload_28->y_08);
        } else {
            member = &shop_screen_task->roster->members[self->payload_28->member_56];
            diffs0[0] = member->blocks[0].stats.values[0] - member->blocks[1].stats.values[0];
            diffs0[1] = member->blocks[0].stats.values[1] - member->blocks[1].stats.values[1];
            diffs0[2] = member->blocks[0].stats.values[2] - member->blocks[1].stats.values[2];
            diffs0[3] = member->blocks[0].stats.values[3] - member->blocks[1].stats.values[3];
            diffs0[4] = member->blocks[0].stats.values[4] - member->blocks[1].stats.values[4];
            diffs0[5] = member->blocks[0].stats.values[5] - member->blocks[1].stats.values[5];
            diffs0[6] = member->blocks[0].stats.values[6] - member->blocks[1].stats.values[6];
            DrawMemberDiffs(diffs0, self->payload_28->x_04 - lbl_8034B910,
                            lbl_8034B90C + self->payload_28->y_08);
        }
        text_style_set_colour(0xff201008);
        if (shop_screen_task->roster->members[self->payload_28->member_56].equip[0].id == -1) {
            text_queue_at_position(lbl_8034B904 + self->payload_2c->x_04,
                        lbl_8034B908 + self->payload_2c->y_08, shop_panel_texts[0]);
        } else {
            p2c = self->payload_2c;
            text_queue_at_position(lbl_8034B904 + p2c->x_04, lbl_8034B908 + p2c->y_08,
                        item_data_row_or_blank(shop_screen_task->roster->members[self->payload_28->member_56].equip[0].id));
            member = &shop_screen_task->roster->members[self->payload_28->member_56];
            menu_draw_item_icon(self->payload_2c, &self->payload_2c->x_04, member->equip[0].id,
                        menu_colors_241C[member->blocks[0].stats.element], 10, 6, self->payload_2c->alpha_34);
        }
        DrawMemberStats(&shop_screen_task->roster->members[self->payload_28->member_56].equip[0],
                        self->payload_2c->x_04 - lbl_8034B910, lbl_8034B90C + self->payload_2c->y_08);
        break;
    case 1:
        text_style_set_colour(0xff201008);
        text_queue_at_position(lbl_8034B904 + self->payload_28->x_04, lbl_8034B908 + self->payload_28->y_08,
                    shop_screen_task->info->entries[self->payload_28->member_56].name);
        if (shop_screen_task->info->flags[self->payload_28->member_56] == 0) {
            if (self->payload_24->compare_10 == 1) {
                y = lbl_8034B90C + self->payload_28->y_08;
                x = self->payload_28->x_04 - lbl_8034B910;
                member = &shop_screen_task->roster->members[self->payload_28->member_56];
                DrawMemberTinted(member, 1, 0, x, y);
            } else {
                member = &shop_screen_task->roster->members[self->payload_28->member_56];
                diffs1[0] = member->blocks[1].stats.values[0] - member->blocks[0].stats.values[0];
                diffs1[1] = member->blocks[1].stats.values[1] - member->blocks[0].stats.values[1];
                diffs1[2] = member->blocks[1].stats.values[2] - member->blocks[0].stats.values[2];
                diffs1[3] = member->blocks[1].stats.values[3] - member->blocks[0].stats.values[3];
                diffs1[4] = member->blocks[1].stats.values[4] - member->blocks[0].stats.values[4];
                diffs1[5] = member->blocks[1].stats.values[5] - member->blocks[0].stats.values[5];
                diffs1[6] = member->blocks[1].stats.values[6] - member->blocks[0].stats.values[6];
                DrawMemberDiffs(diffs1, self->payload_28->x_04 - lbl_8034B910,
                                lbl_8034B90C + self->payload_28->y_08);
            }
            menu_draw_item_icon(self->payload_2c, &self->payload_2c->x_04,
                        shop_screen_task->roster->members[self->payload_28->member_56].equip[1].id, -1, 10, 6,
                        self->payload_2c->alpha_34);
        } else {
            DrawMemberStats(&shop_screen_task->roster->members[self->payload_28->member_56].blocks[1].stats,
                            self->payload_28->x_04 - lbl_8034B910, lbl_8034B90C + self->payload_28->y_08);
            member = &shop_screen_task->roster->members[self->payload_28->member_56];
            menu_draw_item_icon(self->payload_2c, &self->payload_2c->x_04, member->equip[0].id,
                        menu_colors_241C[member->blocks[1].stats.element], 10, 6, self->payload_2c->alpha_34);
        }
        text_style_set_colour(0xff201008);
        if (shop_screen_task->roster->members[self->payload_28->member_56].equip[1].id == -1) {
            text_queue_at_position(lbl_8034B904 + self->payload_2c->x_04,
                        lbl_8034B908 + self->payload_2c->y_08, shop_panel_texts[0]);
        } else {
            p2c = self->payload_2c;
            text_queue_at_position(lbl_8034B904 + p2c->x_04, lbl_8034B908 + p2c->y_08,
                        item_data_row_or_blank(shop_screen_task->roster->members[self->payload_28->member_56].equip[1].id));
        }
        DrawMemberStats(&shop_screen_task->roster->members[self->payload_28->member_56].equip[1],
                        self->payload_2c->x_04 - lbl_8034B910, lbl_8034B90C + self->payload_2c->y_08);
        DrawCursor(self);
        break;
    case 2:
        text_style_set_colour(0xff201008);
        text_queue_at_position(lbl_8034B8E8 + self->payload_28->x_04, lbl_8034B908 + self->payload_28->y_08,
                    shop_screen_task->info->entries[4].name);
        if (shop_screen_task->info->flags[self->payload_28->member_56] == 0) {
            DrawShipStats(&shop_screen_task->roster->ships[self->payload_28->member_56].blocks[0].stats, self->payload_28->x_04 - lbl_8034B920, lbl_8034B90C + self->payload_28->y_08);
        } else {
            x = (s32)(self->payload_28->x_04 - lbl_8034B920);
            
            ships = shop_screen_task->roster->ships;
            ship = &ships[self->payload_28->member_56];
            DrawShipTinted(ship, 0, 1, x, lbl_8034B90C + self->payload_28->y_08);
        }
        text_style_set_colour(0xff201008);
        menu_draw_item_icon(self->payload_2c, &self->payload_2c->x_04,
                    shop_screen_task->roster->ships[self->payload_28->member_56].equip[0].id, -1, 7, 6,
                    self->payload_2c->alpha_34);
        p2c = self->payload_2c;
        text_queue_at_position(lbl_8034B8E8 + p2c->x_04, lbl_8034B908 + p2c->y_08,
                    item_data_row_or_blank(shop_screen_task->roster->ships[self->payload_28->member_56].equip[0].id));
        DrawShipEquipStats(&shop_screen_task->roster->ships[self->payload_28->member_56].equip[0], self->payload_2c->x_04 - lbl_8034B924, lbl_8034B90C + self->payload_2c->y_08);
        break;
    case 3:
        text_style_set_colour(0xff201008);
        text_queue_at_position(lbl_8034B8E8 + self->payload_28->x_04, lbl_8034B908 + self->payload_28->y_08,
                    shop_screen_task->info->entries[4].name);
        if (shop_screen_task->info->flags[self->payload_28->member_56] == 0) {
            x = (s32)(self->payload_28->x_04 - lbl_8034B920);
            
            ships = shop_screen_task->roster->ships;
            ship = &ships[self->payload_28->member_56];
            DrawShipTinted(ship, 1, 0, x, lbl_8034B90C + self->payload_28->y_08);
        } else {
            DrawShipStats(&shop_screen_task->roster->ships[self->payload_28->member_56].blocks[1].stats, self->payload_28->x_04 - lbl_8034B920, lbl_8034B90C + self->payload_28->y_08);
        }
        text_style_set_colour(0xff201008);
        menu_draw_item_icon(self->payload_2c, &self->payload_2c->x_04,
                    shop_screen_task->roster->ships[self->payload_28->member_56].equip[1].id, -1, 7, 6,
                    self->payload_2c->alpha_34);
        p2c = self->payload_2c;
        text_queue_at_position(lbl_8034B8E8 + p2c->x_04, lbl_8034B908 + p2c->y_08,
                    item_data_row_or_blank(shop_screen_task->roster->ships[self->payload_28->member_56].equip[1].id));
        sy = lbl_8034B90C + self->payload_2c->y_08;
        x = (s32)(self->payload_2c->x_04 - lbl_8034B920);
        ships = shop_screen_task->roster->ships;
        ship = &ships[self->payload_28->member_56];
        DrawShipEquipTinted(ship, x, sy);
        DrawCursor(self);
        break;
    case 4:
        text_style_set_colour(0xff201008);
        text_queue_at_position(lbl_8034B8E8 + self->payload_28->x_04, lbl_8034B908 + self->payload_28->y_08,
                    shop_screen_task->info->entries[4].name);
        if (shop_screen_task->info->flags[self->payload_28->member_56] == 0) {
            DrawShipStats(&shop_screen_task->roster->ships[self->payload_28->member_56].blocks[0].stats, self->payload_28->x_04 - lbl_8034B920, lbl_8034B90C + self->payload_28->y_08);
        } else {
            x = (s32)(self->payload_28->x_04 - lbl_8034B920);
            
            ships = shop_screen_task->roster->ships;
            ship = &ships[self->payload_28->member_56];
            DrawShipTinted(ship, 0, 1, x, lbl_8034B90C + self->payload_28->y_08);
        }
        text_style_set_colour(0xff201008);
        menu_draw_item_icon(self->payload_2c, &self->payload_2c->x_04,
                    shop_screen_task->roster->ships[self->payload_28->member_56].equip[0].id, -1, 7, 6,
                    self->payload_2c->alpha_34);
        p2c = self->payload_2c;
        text_queue_at_position(lbl_8034B8E8 + p2c->x_04, lbl_8034B908 + p2c->y_08,
                    item_data_row_or_blank(shop_screen_task->roster->ships[self->payload_28->member_56].equip[0].id));
        DrawShipStats(&shop_screen_task->roster->ships[self->payload_28->member_56].equip[0], self->payload_2c->x_04 - lbl_8034B920, lbl_8034B90C + self->payload_2c->y_08);
        break;
    case 5:
        text_style_set_colour(0xff201008);
        text_queue_at_position(lbl_8034B8E8 + self->payload_28->x_04, lbl_8034B908 + self->payload_28->y_08,
                    shop_screen_task->info->entries[4].name);
        if (shop_screen_task->info->flags[self->payload_28->member_56] == 0) {
            x = (s32)(self->payload_28->x_04 - lbl_8034B920);
            
            ships = shop_screen_task->roster->ships;
            ship = &ships[self->payload_28->member_56];
            DrawShipTinted(ship, 1, 0, x, lbl_8034B90C + self->payload_28->y_08);
        } else {
            DrawShipStats(&shop_screen_task->roster->ships[self->payload_28->member_56].blocks[1].stats, self->payload_28->x_04 - lbl_8034B920, lbl_8034B90C + self->payload_28->y_08);
        }
        text_style_set_colour(0xff201008);
        menu_draw_item_icon(self->payload_2c, &self->payload_2c->x_04,
                    shop_screen_task->roster->ships[self->payload_28->member_56].equip[1].id, -1, 7, 6,
                    self->payload_2c->alpha_34);
        p2c = self->payload_2c;
        text_queue_at_position(lbl_8034B8E8 + p2c->x_04, lbl_8034B908 + p2c->y_08,
                    item_data_row_or_blank(shop_screen_task->roster->ships[self->payload_28->member_56].equip[1].id));
        DrawShipStats(&shop_screen_task->roster->ships[self->payload_28->member_56].equip[1], self->payload_2c->x_04 - lbl_8034B920, lbl_8034B90C + self->payload_2c->y_08);
        DrawCursor(self);
        break;
    }
}
