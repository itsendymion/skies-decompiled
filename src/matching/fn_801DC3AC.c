typedef signed int s32;
typedef unsigned int u32;

extern volatile u32 reset_button_state;
extern s32 devkit_report_enabled;
extern char reset_button_message[];

extern s32 fn_802368A8(void);
extern void OSReport(const char *format, ...);

void reset_button_track_copy(void) {
    s32 reset = fn_802368A8();
    u32 state = reset_button_state;

    if ((state & 1) != 0) {
        if (reset == 0) {
            state &= ~1U;
            reset_button_state = state;
            reset_button_state = state | 2;
        }
    } else if (reset != 0) {
        reset_button_state = state | 1;
        if (devkit_report_enabled != 0) {
            OSReport(reset_button_message);
        }
    }
}
