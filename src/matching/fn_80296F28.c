typedef signed int s32;

extern s32 primitive_preset_enabled;
extern s32 loaded_projection;
extern s32 loaded_position_matrix;
extern s32 primitive_preset_current;

void render_forget_loaded_state(void) {
    primitive_preset_current = -1;
    primitive_preset_enabled = -1;
    loaded_projection = 2;
    loaded_position_matrix = 5;
}
