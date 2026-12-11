typedef unsigned int u32;

typedef struct ShipMenuPanelStoreItemCodesVec {
    u32 x;
    u32 y;
    u32 z;
} ShipMenuPanelStoreItemCodesVec;

typedef struct ShipMenuPanelStoreItemCodesState {
    char pad_0[0x24];
    u32 *values;
} ShipMenuPanelStoreItemCodesState;

extern ShipMenuPanelStoreItemCodesState *ship_menu_panel;

/* Store three item-slot codes in the menu-panel payload words 7..9
   (+0x1C..+0x24). */
void ship_menu_panel_store_item_codes(ShipMenuPanelStoreItemCodesVec *src) {
    ShipMenuPanelStoreItemCodesState *state = ship_menu_panel;

    if (state == 0) {
        return;
    }

    state->values[7] = src->x;
    ship_menu_panel->values[8] = src->y;
    ship_menu_panel->values[9] = src->z;
}
