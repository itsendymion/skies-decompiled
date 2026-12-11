typedef unsigned char u8;

typedef struct ShipGridPanelTaskAssetPair {
    void *field_0;
    void *field_4;
} ShipGridPanelTaskAssetPair;

typedef struct ShipGridPanelTaskState {
    unsigned char pad[0x24];
    signed char *field_24;
    ShipGridPanelTaskAssetPair *field_28;
} ShipGridPanelTaskState;

typedef struct ShipGridPanelTaskObject {
    unsigned char pad[0x18];
    u8 flags;
    u8 state;
} ShipGridPanelTaskObject;

extern void *ship_hud_sprites2;
extern ShipGridPanelTaskState *ship_choice_grid;

void *arena_allocate_tracked(int size);
void *sprite_file_find_group(void *arg0, int arg1);
void ship_grid_panel_reset_slots(void);
void ship_grid_panel_draw_two_entries(void);
void ship_grid_panel_draw_cells(void);
void ship_grid_panel_draw_choice_icons(void);

/* Grid-panel task callback: states 0/0xFE load the resource pair and reset
   the grid (ship_grid_panel_reset_slots); state 1 draws while payload byte 0 is 0;
   state 2 -> 0xFF; 0xFF sets the task end flag. */
void ship_grid_panel_task(ShipGridPanelTaskObject *arg0) {
    switch (arg0->state) {
        case 0:
        case 0xFE:
            ship_choice_grid->field_28 = arena_allocate_tracked(8);
            ship_choice_grid->field_28->field_0 = sprite_file_find_group(ship_hud_sprites2, 0x52);
            ship_choice_grid->field_28->field_4 = sprite_file_find_group(ship_hud_sprites2, 0x53);
            ship_grid_panel_reset_slots();
            arg0->state = 1;
            break;
        case 1:
            if (ship_choice_grid->field_24[0] == 0) {
                ship_grid_panel_draw_two_entries();
                ship_grid_panel_draw_cells();
                ship_grid_panel_draw_choice_icons();
            }
            break;
        case 2:
            arg0->state = 0xFF;
            break;
        case 0xFF:
            /* task end flag */
            arg0->flags |= 0x40;
            break;
    }
}
