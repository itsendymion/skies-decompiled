typedef signed int s32;
typedef float f32;

extern void *ship_selected_route;
extern f32 ship_battle_clock_rate;
extern f32 ship_battle_clock;
extern const f32 lbl_8034AA08;

extern s32 message_window_is_showing(void);
extern void ship_party_panel_set_hidden(s32 value);
extern void ship_command_transition_step(s32 action);
extern s32 ship_cut_in_timeline_step(s32 value);

void ship_cut_in_update_dispatch(void)
{
    s32 action;
    if (ship_selected_route == 0 || lbl_8034AA08 == ship_battle_clock_rate) {
        if (message_window_is_showing() == 1) {
            ship_party_panel_set_hidden(1);
        }
    } else if ((action = ship_cut_in_timeline_step((s32)ship_battle_clock)) != 0) {
        ship_command_transition_step(action);
    }
}
