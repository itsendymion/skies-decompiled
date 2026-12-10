typedef unsigned int u32;

typedef struct Fn80133030Vec {
    u32 x;
    u32 y;
    u32 z;
} Fn80133030Vec;

typedef struct Fn80133030State {
    char pad_0[0x24];
    u32 *values;
} Fn80133030State;

extern Fn80133030State *ship_menu_panel;

/* Store three item-slot codes in the menu-panel payload words 7..9
   (+0x1C..+0x24). */
void ship_menu_panel_store_item_codes(Fn80133030Vec *src) {
    Fn80133030State *state = ship_menu_panel;

    if (state == 0) {
        return;
    }

    state->values[7] = src->x;
    ship_menu_panel->values[8] = src->y;
    ship_menu_panel->values[9] = src->z;
}
