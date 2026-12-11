typedef signed char s8;
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;
typedef float f32;

typedef struct ShipMenuPanelDrawNumbersPayload {
    u8 pad00[4];
    s8 field04;
    u8 pad05[3];
    s32 field08;
    s32 field0C;
    s32 field10;
    s32 field14;
    void *field18;
} ShipMenuPanelDrawNumbersPayload;

typedef struct ShipMenuPanelDrawNumbersState {
    u8 pad00[0x24];
    ShipMenuPanelDrawNumbersPayload *field24;
} ShipMenuPanelDrawNumbersState;

typedef struct ShipMenuPanelDrawNumbersArg {
    signed short x;
    signed short y;
    s32 value;
    f32 scale;
    f32 zero;
    s32 color;
} ShipMenuPanelDrawNumbersArg;

extern ShipMenuPanelDrawNumbersState *ship_menu_panel;
extern const f32 lbl_8034A650;
extern const f32 lbl_8034A660;

extern void ship_draw_right_aligned_number(void *arg0, s32 arg1);
extern f32 text_style_get_depth(void);
extern void text_style_set_depth(f32 value);
extern void text_colour_stack_push(void);
extern void text_style_set_colour(s32 value);
extern void text_queue_at_position(s32 x, s32 y, void *arg2);
extern void text_colour_stack_pop(s32 value);

void ship_menu_panel_draw_numbers(void) {
    ShipMenuPanelDrawNumbersArg arg;
    f32 saved;

    arg.x = 0x37;
    arg.y = 0xC6;
    arg.value = ship_menu_panel->field24->field04;
    arg.scale = lbl_8034A660;
    arg.zero = lbl_8034A650;
    arg.color = -0x373738;
    ship_draw_right_aligned_number(&arg, 0xC);

    arg.x = 0x70;
    arg.y = 0xC6;
    arg.value = ship_menu_panel->field24->field08;
    arg.scale = lbl_8034A660;
    arg.zero = lbl_8034A650;
    arg.color = -0x373738;
    ship_draw_right_aligned_number(&arg, 0xC);

    arg.x = 0x94;
    arg.y = 0xC6;
    arg.value = ship_menu_panel->field24->field0C;
    arg.scale = lbl_8034A660;
    arg.zero = lbl_8034A650;
    arg.color = -0x373738;
    ship_draw_right_aligned_number(&arg, 0xC);

    arg.x = 0x67;
    arg.y = 0xFF;
    arg.value = ship_menu_panel->field24->field10;
    arg.scale = lbl_8034A660;
    arg.zero = lbl_8034A650;
    arg.color = -0x373738;
    ship_draw_right_aligned_number(&arg, 0xC);

    if (ship_menu_panel->field24->field18 != 0) {
        saved = text_style_get_depth();
        text_style_set_depth(lbl_8034A660);
        text_colour_stack_push();
        text_style_set_colour(-0x373738);
        text_queue_at_position(0x15, 0xE1, ship_menu_panel->field24->field18);
        text_colour_stack_pop(1);
        text_style_set_depth(saved);
    }
}
