typedef int s32;

typedef struct {
    char pad[0x24];
    s32 state;
} DrawContextChooseLayerPathUnkEntry;

extern DrawContextChooseLayerPathUnkEntry draw_context_stack[];
extern s32 draw_context_depth;
extern s32 field_fog_enabled;

extern void fade_layer_apply_fog(void);
extern void fog_turn_off_twin(void);

/*
 * Selects the screen-layer path from the current render-state stack
 * record: fade_layer_apply_fog when its state and the global enable are both 1,
 * otherwise fog_turn_off_twin.
 */
void draw_context_choose_layer_path(void) {
    if (draw_context_stack[draw_context_depth].state == 1 && field_fog_enabled == 1) {
        fade_layer_apply_fog();
    } else {
        fog_turn_off_twin();
    }
}
