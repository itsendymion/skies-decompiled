typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct ShipPartDrawStatColumnsPanel {
    u8 pad_00[4];
    s32 kind_04;
    u8 pad_08[0x24];
    f32 x_2C;
    f32 y_30;
    u8 pad_34[0x40];
    f32 layer_74;
} ShipPartDrawStatColumnsPanel;

typedef struct ShipPartDrawStatColumnsEquipment {
    u8 pad_00[0x14];
    s16 stat_14;
    s16 stat_16;
    s8 stat_18;
    s8 stat_19;
    u8 pad_1A[0xA];
} ShipPartDrawStatColumnsEquipment;

typedef struct ShipPartDrawStatColumnsLoadout {
    u8 pad_00[0x18];
    s16 equipment_18[5];
} ShipPartDrawStatColumnsLoadout;

typedef struct ShipPartDrawStatColumnsState {
    u8 pad_00[4];
    ShipPartDrawStatColumnsLoadout *loadout_04;
    void *values_08;
} ShipPartDrawStatColumnsState;

typedef struct ShipPartDrawStatColumnsConfig {
    u8 pad_000[0x52C];
    s32 slot_52C;
} ShipPartDrawStatColumnsConfig;

extern ShipPartDrawStatColumnsState menu_screen_table;
extern ShipPartDrawStatColumnsConfig menu_page_records;
extern ShipPartDrawStatColumnsEquipment ship_cannon_records[];
extern const f32 lbl_8034B444;
extern char crew_stat_panel_draw_ship_part_preview_text[2];

extern void menu_draw_eight_digit_number(f32 x, f32 y, f32 depth, s32 value, u32 color, s32 flag);
extern void text_queue_at_position(s32 x, s32 y, char *text);
extern f32 text_style_get_depth(void);
extern void text_style_set_depth(f32 value);
extern void text_colour_stack_push(void);
extern void text_style_set_colour(u32 color);
extern void text_colour_stack_pop(s32 value);

/* Higher is better: equal grey, better green, worse red. */
static inline u32 fn_801900F8_color(s32 value, s32 other)
{
    u32 color;

    if (value == other) {
        color = 0xFF201008;
    } else if (value > other) {
        color = 0xFF2B5000;
    } else {
        color = 0xFF800000;
    }
    return color;
}

/* Lower is better (used for stat_19). */
static inline u32 fn_801900F8_color_low(s32 value, s32 other)
{
    u32 color;

    if (value == other) {
        color = 0xFF201008;
    } else if (value < other) {
        color = 0xFF2B5000;
    } else {
        color = 0xFF800000;
    }
    return color;
}

/* Unchanged values draw a dash, changed values a coloured number. */
static inline void fn_801900F8_number(ShipPartDrawStatColumnsPanel *panel, f32 x, f32 y, s32 value, u32 color)
{
    if (color == 0xFF201008) {
        text_queue_at_position((s32)x, (s32)y, crew_stat_panel_draw_ship_part_preview_text);
    } else {
        menu_draw_eight_digit_number(x, y, lbl_8034B444 + panel->layer_74, value, color, 0);
    }
}

/* Draws the four stat columns of ship part `id` against the part in the current slot. */
void ship_part_draw_stat_columns(ShipPartDrawStatColumnsPanel *panel, s32 id)
{
    s16 x;
    s16 y;
    s32 highlight;
    s16 current;
    ShipPartDrawStatColumnsLoadout *loadout;
    ShipPartDrawStatColumnsConfig *config;
    f32 saved;
    s32 value;
    u32 color;

    x = panel->x_2C;
    y = panel->y_30;
    highlight = 0;
    loadout = menu_screen_table.loadout_04;
    config = &menu_page_records;
    switch (panel->kind_04) {
    case 0x70:
        x += 12;
        break;
    case 0x71:
        highlight = 1;
        x += 12;
        break;
    case 0x74:
        break;
    }
    current = loadout->equipment_18[config->slot_52C];
    saved = text_style_get_depth();
    text_style_set_depth(lbl_8034B444 + panel->layer_74);
    text_colour_stack_push();
    text_style_set_colour(0xFF201008);

    value = id == -1 ? 0 : ship_cannon_records[id - 0x190].stat_14;
    color = fn_801900F8_color(value, ship_cannon_records[current - 0x190].stat_14);
    if (highlight == 1) {
        fn_801900F8_number(panel, x + 0x33, y + 0x22, value, color);
    } else {
        menu_draw_eight_digit_number(x + 0x33, y + 0x22, lbl_8034B444 + panel->layer_74, value, 0xFF201008, 0);
    }

    value = id == -1 ? 0 : ship_cannon_records[id - 0x190].stat_16;
    color = fn_801900F8_color(value, ship_cannon_records[current - 0x190].stat_16);
    if (highlight == 1) {
        fn_801900F8_number(panel, x + 0x7B, y + 0x22, value, color);
    } else {
        if (value == -1) {
            value = 999;
        }
        menu_draw_eight_digit_number(x + 0x7B, y + 0x22, lbl_8034B444 + panel->layer_74, value, 0xFF201008, 0);
    }

    value = id == -1 ? 0 : ship_cannon_records[id - 0x190].stat_19;
    color = fn_801900F8_color_low(value, ship_cannon_records[current - 0x190].stat_19);
    if (highlight == 1) {
        fn_801900F8_number(panel, x + 0xC3, y + 0x22, value, color);
    } else {
        menu_draw_eight_digit_number(x + 0xC3, y + 0x22, lbl_8034B444 + panel->layer_74, value, 0xFF201008, 0);
    }

    value = id == -1 ? 0 : ship_cannon_records[id - 0x190].stat_18;
    color = fn_801900F8_color(value, ship_cannon_records[current - 0x190].stat_18);
    if (highlight == 1) {
        fn_801900F8_number(panel, x + 0x10B, y + 0x22, value, color);
    } else {
        menu_draw_eight_digit_number(x + 0x10B, y + 0x22, lbl_8034B444 + panel->layer_74, value, 0xFF201008, 0);
    }

    text_colour_stack_pop(1);
    text_style_set_depth(saved);
}
