typedef signed int s32;

typedef void (*Func)(void);

extern s32 lbl_80347110;
extern Func lbl_802EBBB4[];
extern s32 lbl_8034713C;
extern s32 lbl_80347140;
extern char lbl_80347134;

void field_menu_draw_backdrop(void);
void rumble_apply_packet(s32 arg0, void *arg1);
void rumble_stop_and_clear(s32 arg0);

/* Field-menu active state (field_menu_screen_task state 2): draws the backdrop, runs
 * the current screen handler from lbl_802EBBB4 and counts down a pending
 * packet sent to handle lbl_80347140, closing it when the count expires.
 */
void field_menu_active_state(void) {
    field_menu_draw_backdrop();
    /* 20 screen handlers + null terminator; index unchecked */
    lbl_802EBBB4[lbl_80347110]();

    if (lbl_8034713C != 0) {
        rumble_apply_packet(lbl_80347140, &lbl_80347134);
        lbl_8034713C--;
        if (lbl_8034713C <= 0) {
            rumble_stop_and_clear(lbl_80347140);
        }
    }
}
