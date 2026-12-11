typedef unsigned short u16;
typedef unsigned int u32;

typedef struct BattleRenderModeFromSceneState {
    u16 mode;
    char pad2[0x2a];
} BattleRenderModeFromSceneState;

extern BattleRenderModeFromSceneState battle_stage_state;
extern void battle_render_set_secondary_mode(u32 flags);

/* Selects the global mode word for battle_render_set_secondary_mode from the u16 mode at
   battle_stage_state + 0x0. */
void battle_render_mode_from_scene(void) {
    BattleRenderModeFromSceneState *state = &battle_stage_state;
    u16 value = state->mode;

    if (value == 0xf || value == 0x10 || value == 0x1f) {
        battle_render_set_secondary_mode(0x10004000);
    } else if (value == 0x6e || value == 0x71 || value == 0x74 || value == 0x78 || value == 0x80 || value == 0x82) {
        battle_render_set_secondary_mode(0x10104000);
    } else if (value == 0x1e) {
        battle_render_set_secondary_mode(0x10008000);
    } else {
        battle_render_set_secondary_mode(0x08000000);
    }
}
