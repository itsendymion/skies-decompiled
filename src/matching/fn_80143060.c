typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct ShipPartyMenuOpenResource {
    u8 state_00[0x18];
    u8 flags_18;
    u8 state_19[0x0B];
    u32 value_24;
    u32 value_28;
} ShipPartyMenuOpenResource;

typedef struct ShipPartyMenuOpenSharedState {
    u8 state_00[0x0C];
    ShipPartyMenuOpenResource *resource_0C;
} ShipPartyMenuOpenSharedState;

typedef struct ShipPartyMenuOpenHandle {
    s32 state_00;
} ShipPartyMenuOpenHandle;

extern ShipPartyMenuOpenHandle *ship_party_menu_caller;
extern s32 ship_menu_selection_first;
extern s32 ship_menu_selection_second;
extern s32 ship_menu_published_first;
extern s32 ship_menu_published_second;
extern ShipPartyMenuOpenSharedState ship_battle_menu;

extern void ship_status_hud_set_state(s32 value);
extern void ship_status_hud_set_hide(s32 value);
extern void ship_command_wheel_set_hidden(s32 value);
extern void ship_battle_list_set_hidden(s32 value);
extern void ship_rank_panel_set_byte0(u8 value);
extern void ship_choice_grid_show_or_hide(s32 value);
extern void ship_menu_panel_set_hidden(s32 value);
extern void ship_display_slots_hide_all(void);
extern void ship_fade_overlay_set_state(s32 value);
extern void ship_menu_record_reset(void);

void ship_party_menu_open(ShipPartyMenuOpenHandle *handle) {
    ShipPartyMenuOpenSharedState *state;
    ShipPartyMenuOpenResource *resource;

    if (ship_party_menu_caller != 0) {
        if (ship_party_menu_caller != 0) {
            ship_party_menu_caller->state_00 = -1;
            ship_party_menu_caller = 0;
            ship_status_hud_set_state(1);
            ship_status_hud_set_hide(1);
            ship_command_wheel_set_hidden(1);
            ship_battle_list_set_hidden(1);
            ship_rank_panel_set_byte0(1);
            ship_choice_grid_show_or_hide(1);
            ship_menu_panel_set_hidden(1);
            ship_display_slots_hide_all();
            ship_fade_overlay_set_state(22);

            state = &ship_battle_menu;
            if (state != 0) {
                resource = state->resource_0C;
                if (resource != 0) {
                    if (resource != 0) {
                        resource->value_24 = 0;
                        resource->value_28 = 0;
                        resource->flags_18 |= 0x40;
                    }
                    state->resource_0C = 0;
                }
            }

            ship_menu_published_first = ship_menu_selection_first;
            ship_menu_published_second = ship_menu_selection_second;
            ship_menu_selection_first = -1;
            ship_menu_selection_second = -1;
            ship_menu_record_reset();
        }
    }

    ship_party_menu_caller = handle;
    handle->state_00 = 0;
    ship_menu_record_reset();
}
