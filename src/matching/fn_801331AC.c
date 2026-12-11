typedef signed char s8;
typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;

typedef struct ShipResultsPanelTaskState {
    s8 phase_00;
    s8 step_01;
    s8 field_02;
    s8 field_03;
    s8 field_04;
    u8 pad_05[3];
    s32 field_08;
    s32 field_0C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 values_1C[3];
} ShipResultsPanelTaskState;

typedef struct ShipResultsPanelTaskRoot {
    u8 pad_00[0x24];
    ShipResultsPanelTaskState *state_24;
    u32 *handles_28;
} ShipResultsPanelTaskRoot;

typedef struct ShipResultsPanelTaskTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
} ShipResultsPanelTaskTask;

extern ShipResultsPanelTaskRoot *ship_menu_panel;
extern void *ship_hud_sprites0;

extern void *arena_allocate_tracked(s32 size);
extern u32 sprite_file_find_group(void *table, s32 index);
extern void ship_results_panel_swap_headers(void);
extern void ship_results_panel_draw(void);
extern void ship_menu_panel_draw_numbers(void);
extern void ship_menu_panel_draw_state_icons(void);

void ship_results_panel_task(ShipResultsPanelTaskTask *task)
{
    s32 defaults[3];
    s32 i;

    switch (task->state_19) {
    case 0:
    case 254:
        ship_menu_panel->handles_28 = arena_allocate_tracked(0x2C);
        ship_menu_panel->handles_28[0] = sprite_file_find_group(ship_hud_sprites0, 0);
        ship_menu_panel->handles_28[1] = sprite_file_find_group(ship_hud_sprites0, 8);
        ship_menu_panel->handles_28[2] = sprite_file_find_group(ship_hud_sprites0, 2);
        ship_menu_panel->handles_28[3] = sprite_file_find_group(ship_hud_sprites0, 0xE);
        ship_menu_panel->handles_28[4] = sprite_file_find_group(ship_hud_sprites0, 0x10);
        ship_menu_panel->handles_28[5] = sprite_file_find_group(ship_hud_sprites0, 0xF);
        ship_menu_panel->handles_28[6] = sprite_file_find_group(ship_hud_sprites0, 0x14);
        ship_menu_panel->handles_28[7] = sprite_file_find_group(ship_hud_sprites0, 1);
        ship_menu_panel->handles_28[8] = sprite_file_find_group(ship_hud_sprites0, 0x13);
        ship_menu_panel->handles_28[9] = sprite_file_find_group(ship_hud_sprites0, 0x11);
        ship_menu_panel->handles_28[10] = sprite_file_find_group(ship_hud_sprites0, 0x12);
        ship_menu_panel->state_24->field_02 = 0;
        ship_menu_panel->state_24->field_03 = 0;
        ship_menu_panel->state_24->field_04 = 10;
        ship_menu_panel->state_24->field_08 = 7;
        ship_menu_panel->state_24->field_0C = 7;
        ship_menu_panel->state_24->field_10 = 60000;
        ship_menu_panel->state_24->field_14 = 100000;
        if (ship_menu_panel != 0) {
            ship_menu_panel->state_24->field_18 = 0;
        }
        defaults[0] = 0;
        defaults[1] = 2;
        defaults[2] = 3;
        if (ship_menu_panel != 0) {
            for (i = 0; i < 3; i++) {
                ship_menu_panel->state_24->values_1C[i] = defaults[i];
            }
        }
        task->state_19 = 1;
        break;
    case 1:
        switch (ship_menu_panel->state_24->step_01) {
        case 0x11:
            ship_results_panel_swap_headers();
            if (ship_menu_panel != 0) {
                ship_menu_panel->state_24->step_01 = 0;
            }
        case 0:
        default:
            if (ship_menu_panel->state_24->phase_00 == 0) {
                ship_results_panel_draw();
                ship_menu_panel_draw_numbers();
                ship_menu_panel_draw_state_icons();
            }
            break;
        }
        break;
    case 2:
        task->state_19 = (u8)-1;
        break;
    case 255:
        task->flags_18 |= 0x40;
        break;
    }
}
