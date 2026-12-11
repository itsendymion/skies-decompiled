typedef signed char s8;
typedef unsigned int u32;

typedef struct ShipResultsPanelSwapHeadersState {
    s8 pad00[0x24];
    s8 *field24;
    void ****field28;
} ShipResultsPanelSwapHeadersState;

extern void *ship_hud_sprites0;
extern ShipResultsPanelSwapHeadersState *ship_menu_panel;
extern void *sprite_file_find_group(void *table, u32 index);

void ship_results_panel_swap_headers(void) {
    void *first;
    void *second;

    switch (ship_menu_panel->field24[2]) {
    case 0:
        first = sprite_file_find_group(ship_hud_sprites0, 8);
        second = sprite_file_find_group(ship_hud_sprites0, 2);
        break;
    case 1:
        first = sprite_file_find_group(ship_hud_sprites0, 9);
        second = sprite_file_find_group(ship_hud_sprites0, 3);
        break;
    case 2:
        first = sprite_file_find_group(ship_hud_sprites0, 0xA);
        second = sprite_file_find_group(ship_hud_sprites0, 4);
        break;
    case 3:
        first = sprite_file_find_group(ship_hud_sprites0, 0xB);
        second = sprite_file_find_group(ship_hud_sprites0, 5);
        break;
    case 4:
        first = sprite_file_find_group(ship_hud_sprites0, 0xC);
        second = sprite_file_find_group(ship_hud_sprites0, 6);
        break;
    case 5:
        first = sprite_file_find_group(ship_hud_sprites0, 0xD);
        second = sprite_file_find_group(ship_hud_sprites0, 7);
        break;
    default:
        first = sprite_file_find_group(ship_hud_sprites0, 8);
        second = sprite_file_find_group(ship_hud_sprites0, 2);
        break;
    }

    ship_menu_panel->field28[1] = first;
    ship_menu_panel->field28[2] = second;
    ship_menu_panel->field28[3][1][5] = (void *)0xFF808080;
}
