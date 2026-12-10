typedef signed int s32;

extern s32 main_mode_states[];
extern s32 main_mode;

void main_mode_enter(s32 index) {
    main_mode = index;
    main_mode_states[index] = 0;
}
