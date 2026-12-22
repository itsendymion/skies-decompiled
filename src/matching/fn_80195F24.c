typedef signed int s32;

typedef void (*Func)(void);

extern s32 field_menu_screen;
extern Func field_menu_screen_handlers[];
extern s32 rumble_sample_frames;
extern s32 rumble_sample_pad;
extern char rumble_sample_packet;

void field_menu_draw_backdrop(void);
void rumble_apply_packet(s32 arg0, void *arg1);
void rumble_stop_and_clear(s32 arg0);

/* Field-menu active state (field_menu_screen_task state 2): draws the backdrop, runs
 * the current screen handler from field_menu_screen_handlers and counts down a pending
 * packet sent to handle rumble_sample_pad, closing it when the count expires.
 */
void field_menu_active_state(void) {
    field_menu_draw_backdrop();
    /* 20 screen handlers + null terminator; index unchecked */
    field_menu_screen_handlers[field_menu_screen]();

    if (rumble_sample_frames != 0) {
        rumble_apply_packet(rumble_sample_pad, &rumble_sample_packet);
        rumble_sample_frames--;
        if (rumble_sample_frames <= 0) {
            rumble_stop_and_clear(rumble_sample_pad);
        }
    }
}
