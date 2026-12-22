typedef signed int s32;
typedef unsigned char u8;

/* main_mode_states: one s32 state per main mode (main_mode_enter clears [index]);
   +0x0C is the mode-3 title front-end state, +0x18 the mode-6 state. */
typedef struct ModeStateArray {
    u8 pad_00[0x18];
    s32 mode6_state_18;
} ModeStateArray;

extern char warp_request_by_name_message[];
extern char warp_name[];
extern ModeStateArray main_mode_states;

extern void debug_print_compiled_out(const char* message, ...);
extern char* fn_8025F120(char* dst, const char* src);

void warp_request_by_name(const char* route_name) {
    ModeStateArray* task_state;

    if (route_name == 0) {
        debug_print_compiled_out(warp_request_by_name_message, route_name);
    }

    fn_8025F120(warp_name, route_name);

    task_state = &main_mode_states;
    task_state->mode6_state_18 = 0xF;
}
