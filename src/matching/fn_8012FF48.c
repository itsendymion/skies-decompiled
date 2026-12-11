typedef signed char s8;
typedef unsigned char u8;

typedef struct ShipRankPanelSetRowCountState {
    u8 pad0[0x24];
    u8 *field_24;
    u8 *field_28;
} ShipRankPanelSetRowCountState;

extern void *ship_hud_sprites2;
extern void *ship_hud_sprites3;
extern ShipRankPanelSetRowCountState *ship_rank_panel;

void *sprite_file_find_group(void *arg0, int arg1);

/* Stores the panel's row count (payload +0x94) and loads its four
 * resources, from ship_hud_sprites2 for three rows, else from ship_hud_sprites3. */
void ship_rank_panel_set_row_count(s8 arg0) {
    ship_rank_panel->field_24[0x94] = arg0;

    if (arg0 == 3) {
        *(void **)(ship_rank_panel->field_28 + 0x00) = sprite_file_find_group(ship_hud_sprites2, 0x64);
        *(void **)(ship_rank_panel->field_28 + 0x10) = sprite_file_find_group(ship_hud_sprites2, 0x68);
        *(void **)(ship_rank_panel->field_28 + 0x18) = sprite_file_find_group(ship_hud_sprites2, 0x84);
        *(void **)(ship_rank_panel->field_28 + 0x04) = sprite_file_find_group(ship_hud_sprites2, 0x83);
    } else {
        *(void **)(ship_rank_panel->field_28 + 0x00) = sprite_file_find_group(ship_hud_sprites3, 0x64);
        *(void **)(ship_rank_panel->field_28 + 0x10) = sprite_file_find_group(ship_hud_sprites3, 0x68);
        *(void **)(ship_rank_panel->field_28 + 0x18) = sprite_file_find_group(ship_hud_sprites3, 0x84);
        *(void **)(ship_rank_panel->field_28 + 0x04) = sprite_file_find_group(ship_hud_sprites3, 0x83);
    }
}
