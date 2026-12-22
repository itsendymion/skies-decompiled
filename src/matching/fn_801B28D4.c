typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;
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

typedef struct MenuPayload {
    f32 scale_00;
    u8 pad_04[0x20];
    f32 x_24;
    f32 y_28;
    f32 origin_2C[2];
    f32 alpha_34;
    u8 pad_38[0x1A];
    u16 mode_52;
    u16 field_54;
    u16 id_56;
} MenuPayload;

typedef struct MenuData {
    u8 pad_00[8];
    u32 last_id_08;
    u8 pad_0C[4];
    s32 mode_10;
} MenuData;

typedef struct MenuTask {
    u8 pad_00[0x24];
    MenuData *data_24;
    MenuPayload *payload_28;
} MenuTask;

typedef struct PartyMember {
    char *name_00;
    s8 id_04;
    u8 pad_05[0x1F];
} PartyMember;

typedef struct PartyTable {
    u8 pad_00[0x35];
    u8 count_35;
    u8 pad_36[2];
    PartyMember members_38[4];
} PartyTable;

/* shop_fill_equipment_stats / shop_fill_ship_part_stats stat block (0x18 bytes). */
typedef struct Stats {
    s16 id;
    s16 category;
    s16 value_04;
    s16 values[8];
    s16 tail;
} Stats;

typedef struct PartyStatus {
    u8 pad_00[0x34];
    Stats current_34;
    u32 colors_4C[7];
    Stats next_68;
    u8 pad_80[0x1C];
} PartyStatus;

typedef struct Party {
    u8 pad_00[0x24];
    PartyTable *table_24;
    PartyStatus *status_28;
} Party;

typedef struct GameConfig {
    u8 pad_00[6];
    s8 mode_06;
    u8 pad_07[0x119];
} GameConfig;

typedef struct SaveData {
    u8 pad_0000[0x1568];
    s8 ship_1568;
} SaveData;

extern u8 menu_resource_root[];
extern Party *shop_screen_task;
extern void *shop_panel_texts[];
extern GameConfig script_byte_variables;
extern SaveData game_progress;
__declspec(section ".sdata2") extern char stat_decrease_mark[];
__declspec(section ".sdata2") extern char stat_increase_mark[];
extern const f32 lbl_8034B8B4;
extern const f32 lbl_8034B8E0;
extern const f32 lbl_8034B904;
extern const f32 lbl_8034B90C;
extern const f32 lbl_8034B938;
extern const f32 lbl_8034B9CC;
extern const f32 lbl_8034B9D0;
extern const f32 lbl_8034B9D4;
extern const f32 lbl_8034B9D8;

extern f32 text_style_get_depth(void);
extern void text_colour_stack_push(void);
extern void text_style_set_colour(u32 color);
extern void text_style_set_depth(f32 value);
extern void text_colour_stack_pop(s32 value);
extern s32 menu_sprites_draw_run(void *entries, const MenuItem *items, s32 count, f32 *origin,
                       f32 depth, f32 scale_x, f32 scale_y);
extern void menu_sprites_draw_placed_list(void *entries, const MenuItem *items, s32 count, f32 depth,
                        f32 alpha, f32 scale, f32 *origin, u16 index);
extern void *item_data_row_or_blank(s16 id);
extern s8 inventory_owned_count(s16 id);
extern void text_queue_at_position(s16 x, s16 y, void *text);
extern void text_queue_number(s16 x, s16 y, s32 value, s32 format);
extern void menu_draw_mode_number(f32 x, f32 y, s32 value, u32 format);
extern s32 shop_fill_equipment_stats(Stats *stats, s16 id);
extern s32 shop_fill_ship_part_stats(Stats *stats, s16 id);
extern void menu_draw_item_icon(MenuPayload *payload, f32 *position, s16 id, s32 mode, s32 dx, s16 dy,
                        f32 alpha);
extern void shop_preview_member_equipment(s16 id, u16 member);
extern s32 equipment_check_usable(s32 member, s16 id);
extern s32 shop_row_has_equipped(s16 id, u8 member);
extern void shop_draw_comparison_slots(MenuTask *task);
extern void shop_draw_ship_accessory_rows(MenuTask *task);
extern void shop_draw_ship_cannon_stat_rows(MenuTask *task);
extern void shop_draw_ship_cannon_rows(MenuTask *task);

static inline s32 is_restricted(void)
{
    switch (script_byte_variables.mode_06) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 12:
        return 1;
    }
    if (game_progress.ship_1568 == -1) {
        return 1;
    }
    return 0;
}

static inline void draw_stats(Stats *stats, f32 x, f32 y)
{
    menu_draw_mode_number(x + stat_positions_2434[0].x, y + stat_positions_2434[0].y, stats->values[0], 0xC004);
    menu_draw_mode_number(x + stat_positions_2434[1].x, y + stat_positions_2434[1].y, stats->values[1], 0xC004);
    menu_draw_mode_number(x + stat_positions_2434[2].x, y + stat_positions_2434[2].y, stats->values[2], 0xC004);
    menu_draw_mode_number(x + stat_positions_2434[3].x, y + stat_positions_2434[3].y, stats->values[3], 0xC004);
    menu_draw_mode_number(x + stat_positions_2434[4].x, y + stat_positions_2434[4].y, stats->values[4], 0xC004);
    menu_draw_mode_number(x + stat_positions_2434[5].x, y + stat_positions_2434[5].y, stats->values[5], 0xC004);
    menu_draw_mode_number(x + stat_positions_2434[6].x, y + stat_positions_2434[6].y, stats->values[6], 0xC004);
}

/* One value in its comparison colour (the colour is loaded last, at the call). */
static inline void draw_coloured_stat(f32 x, f32 y, s32 value, u32 color)
{
    text_style_set_colour(color);
    menu_draw_mode_number(x, y, value, 0xC004);
}

/* The seven next-level values, each tinted with its own colour. */
static inline void draw_next_stats(Stats *next, u32 *colors, s16 x, s16 y)
{
    const Position *pos = stat_positions_2434;

    draw_coloured_stat(x + pos[0].x, y + pos[0].y, next->values[0], colors[0]);
    draw_coloured_stat(x + pos[1].x, y + pos[1].y, next->values[1], colors[1]);
    draw_coloured_stat(x + pos[2].x, y + pos[2].y, next->values[2], colors[2]);
    draw_coloured_stat(x + pos[3].x, y + pos[3].y, next->values[3], colors[3]);
    draw_coloured_stat(x + pos[4].x, y + pos[4].y, next->values[4], colors[4]);
    draw_coloured_stat(x + pos[5].x, y + pos[5].y, next->values[5], colors[5]);
    draw_coloured_stat(x + pos[6].x, y + pos[6].y, next->values[6], colors[6]);
    text_style_set_colour(0xFF201008);
}

static inline void draw_stat_change(s16 x, s16 y, s16 change)
{
    if (change != 0) {
        if (change < 0) {
            text_style_set_colour(0xFFA00000);
            text_queue_at_position(x, y, stat_decrease_mark);
            text_queue_number(x, y, (u16)-change, 0xC004);
        } else {
            text_style_set_colour(0xFF00A000);
            text_queue_at_position(x, y, stat_increase_mark);
            text_queue_number(x, y, change, 0xC004);
        }
    }
}

/* Signed per-stat differences at the stat positions. */
static inline void draw_changes(s16 *changes, s16 x, s16 y)
{
    s16 k;

    text_colour_stack_push();
    for (k = 0; k < 7; k++) {
        draw_stat_change(x + stat_positions_2434[k].x, y + stat_positions_2434[k].y, changes[k]);
    }
    text_colour_stack_pop(1);
}

static inline void draw_stat_changes(PartyStatus *status, s16 x, s16 y)
{
    s16 changes[7];

    changes[0] = status->next_68.values[0] - status->current_34.values[0];
    changes[1] = status->next_68.values[1] - status->current_34.values[1];
    changes[2] = status->next_68.values[2] - status->current_34.values[2];
    changes[3] = status->next_68.values[3] - status->current_34.values[3];
    changes[4] = status->next_68.values[4] - status->current_34.values[4];
    changes[5] = status->next_68.values[5] - status->current_34.values[5];
    changes[6] = status->next_68.values[6] - status->current_34.values[6];
    draw_changes(changes, x, y);
}

static inline void draw_weapon_stats(Stats *stats, s16 x, s16 y)
{
    text_queue_number(x + stat_columns_24A4[0][0], y, stats->values[0], 0xC004);
    text_queue_number(x + stat_columns_24A4[0][1], y, stats->values[3], 0xC004);
    text_queue_number(x + stat_columns_24A4[0][2], y, stats->values[5], 0xC004);
    text_queue_number(x + stat_columns_24A4[0][3], y, stats->values[6], 0xC001);
}

static inline void draw_armor_stats(Stats *stats, s16 x, s16 y)
{
    text_queue_number(x + stat_columns_24B4[0][0], y, stats->values[1], 0xC004);
    text_queue_number(x + stat_columns_24B4[0][1], y, stats->values[2], 0xC004);
    text_queue_number(x + stat_columns_24B4[0][2], y, stats->values[4], 0xC004);
    text_queue_number(x + stat_columns_24B4[0][3], y, stats->values[7], 0xC004);
}

void shop_stat_comparison_page(MenuTask *task)
{
    MenuPayload *p;
    f32 saved;
    Stats item;
    Stats ship;
    u32 i;

    p = task->payload_28;
    saved = text_style_get_depth();
    text_colour_stack_push();
    text_style_set_colour(0xFF201008);
    menu_sprites_draw_run(menu_resource_root + 8, menu_lists_0764[p->mode_52].items,
                menu_lists_0764[p->mode_52].count, &p->x_24, p->scale_00, 1.0f, 1.0f);
    menu_sprites_draw_placed_list(menu_resource_root + 8, menu_items_0784, 1, p->scale_00, p->alpha_34, 1.0f,
                p->origin_2C, p->mode_52);
    text_style_set_depth(lbl_8034B8B4 + p->scale_00);
    text_queue_at_position(lbl_8034B904 + p->x_24, lbl_8034B9D0 + p->y_28,
                item_data_row_or_blank(p->id_56));
    text_queue_at_position(lbl_8034B938 + p->x_24, lbl_8034B90C + p->y_28,
                shop_panel_texts[6]);
    text_queue_number(lbl_8034B9CC + p->x_24, lbl_8034B90C + p->y_28,
                inventory_owned_count(p->id_56), 0xC002);

    switch (p->mode_52) {
    case 0:
        menu_draw_item_icon(p, &p->x_24, p->id_56, -1, 0x12, 4, p->alpha_34);
        shop_fill_equipment_stats(&item, p->id_56);
        text_style_set_colour(0xFF201008);
        draw_stats(&item, p->x_24, lbl_8034B90C + p->y_28);
        if (p->id_56 != task->data_24->last_id_08) {
            task->data_24->last_id_08 = p->id_56;
            for (i = 0; i < shop_screen_task->table_24->count_35; i++) {
                shop_preview_member_equipment(p->id_56, i);
            }
        }
        for (i = 0; i < shop_screen_task->table_24->count_35; i++) {
            switch (task->data_24->mode_10) {
            case 0:
                if (equipment_check_usable(shop_screen_task->table_24->members_38[i].id_04, p->id_56)) {
                    text_style_set_colour(0xFF201008);
                    text_queue_at_position(lbl_8034B9D4 + p->x_24,
                                lbl_8034B9D8 + p->y_28 + i * 25,
                                shop_screen_task->table_24->members_38[i].name_00);
                    if (shop_screen_task->status_28[i].current_34.id == -1) {
                        draw_stat_changes(&shop_screen_task->status_28[i], p->x_24,
                                          lbl_8034B9D8 + p->y_28 + i * 25);
                    } else if (shop_row_has_equipped(p->id_56, i)) {
                        text_queue_at_position(lbl_8034B8E0 + p->x_24,
                                    lbl_8034B9D8 + p->y_28 + i * 25, shop_panel_texts[2]);
                    } else {
                        draw_stat_changes(&shop_screen_task->status_28[i], p->x_24,
                                          lbl_8034B9D8 + p->y_28 + i * 25);
                    }
                } else {
                    text_style_set_colour(0x40201008);
                    text_queue_at_position(lbl_8034B9D4 + p->x_24,
                                lbl_8034B9D8 + p->y_28 + i * 25,
                                shop_screen_task->table_24->members_38[i].name_00);
                    text_queue_at_position(lbl_8034B8E0 + p->x_24,
                                lbl_8034B9D8 + p->y_28 + i * 25, shop_panel_texts[1]);
                }
                break;
            case 1:
                if (equipment_check_usable(shop_screen_task->table_24->members_38[i].id_04, p->id_56)) {
                    text_style_set_colour(0xFF201008);
                    text_queue_at_position(lbl_8034B9D4 + p->x_24,
                                lbl_8034B9D8 + p->y_28 + i * 25,
                                shop_screen_task->table_24->members_38[i].name_00);
                    if (shop_screen_task->status_28[i].current_34.id == -1) {
                        draw_next_stats(&shop_screen_task->status_28[i].next_68,
                                        shop_screen_task->status_28[i].colors_4C, p->x_24,
                                        lbl_8034B9D8 + p->y_28 + i * 25);
                    } else if (shop_row_has_equipped(p->id_56, i)) {
                        text_queue_at_position(lbl_8034B8E0 + p->x_24,
                                    lbl_8034B9D8 + p->y_28 + i * 25, shop_panel_texts[2]);
                    } else {
                        draw_next_stats(&shop_screen_task->status_28[i].next_68,
                                        shop_screen_task->status_28[i].colors_4C, p->x_24,
                                        lbl_8034B9D8 + p->y_28 + i * 25);
                    }
                } else {
                    text_style_set_colour(0x40201008);
                    text_queue_at_position(lbl_8034B9D4 + p->x_24,
                                lbl_8034B9D8 + p->y_28 + i * 25,
                                shop_screen_task->table_24->members_38[i].name_00);
                    text_queue_at_position(lbl_8034B8E0 + p->x_24,
                                lbl_8034B9D8 + p->y_28 + i * 25, shop_panel_texts[1]);
                }
                break;
            case 2:
                if (equipment_check_usable(shop_screen_task->table_24->members_38[i].id_04, p->id_56)) {
                    text_style_set_colour(0xFF201008);
                    menu_draw_item_icon(p, &p->x_24, shop_screen_task->status_28[i].current_34.id, -1, 0x12,
                                60 + i * 25, p->alpha_34);
                    text_queue_at_position(lbl_8034B904 + p->x_24,
                                lbl_8034B9D8 + p->y_28 + i * 25,
                                item_data_row_or_blank(shop_screen_task->status_28[i].current_34.id));
                    if (shop_row_has_equipped(p->id_56, i)) {
                        text_queue_at_position(lbl_8034B904 + p->x_24,
                                    lbl_8034B9D8 + p->y_28 + i * 25,
                                    item_data_row_or_blank(shop_screen_task->status_28[i].current_34.id));
                        text_queue_at_position(lbl_8034B8E0 + p->x_24,
                                    lbl_8034B9D8 + p->y_28 + i * 25, shop_panel_texts[2]);
                    } else {
                        shop_fill_equipment_stats(&item, shop_screen_task->status_28[i].current_34.id);
                        text_style_set_colour(0xFF201008);
                        draw_stats(&item, p->x_24, lbl_8034B9D8 + p->y_28 + i * 25);
                    }
                } else {
                    text_style_set_colour(0x40201008);
                    text_queue_at_position(lbl_8034B904 + p->x_24,
                                lbl_8034B9D8 + p->y_28 + i * 25,
                                item_data_row_or_blank(shop_screen_task->status_28[i].current_34.id));
                    menu_draw_item_icon(p, &p->x_24, shop_screen_task->status_28[i].current_34.id, -1, 0x12,
                                60 + i * 25, 0.7 * p->alpha_34);
                    text_queue_at_position(lbl_8034B8E0 + p->x_24,
                                lbl_8034B9D8 + p->y_28 + i * 25, shop_panel_texts[1]);
                }
                break;
            }
        }
        break;
    case 2:
        text_style_set_colour(0xFF201008);
        shop_fill_ship_part_stats(&ship, p->id_56);
        draw_weapon_stats(&ship, p->x_24, lbl_8034B90C + p->y_28);
        menu_draw_item_icon(p, &p->x_24, p->id_56, -1, 0x10, 4, p->alpha_34);
        if (is_restricted()) {
            text_queue_at_position(lbl_8034B9D4 + p->x_24, lbl_8034B9D8 + p->y_28,
                        shop_panel_texts[10]);
        } else {
            switch (task->data_24->mode_10) {
            case 0:
                shop_draw_ship_cannon_rows(task);
                break;
            case 1:
                shop_draw_ship_cannon_stat_rows(task);
                break;
            }
        }
        break;
    case 1:
        text_style_set_colour(0xFF201008);
        shop_fill_ship_part_stats(&ship, p->id_56);
        draw_armor_stats(&ship, p->x_24, lbl_8034B90C + p->y_28);
        menu_draw_item_icon(p, &p->x_24, p->id_56, -1, 0x10, 4, p->alpha_34);
        if (is_restricted()) {
            text_queue_at_position(lbl_8034B9D4 + p->x_24, lbl_8034B9D8 + p->y_28,
                        shop_panel_texts[10]);
        } else {
            switch (task->data_24->mode_10) {
            case 0:
                shop_draw_ship_accessory_rows(task);
                break;
            case 1:
                shop_draw_comparison_slots(task);
                break;
            }
        }
        break;
    case 3:
        menu_draw_item_icon(p, &p->x_24, p->id_56, -1, 0x10, 4, p->alpha_34);
        break;
    }
    text_colour_stack_pop(1);
    text_style_set_depth(saved);
}
