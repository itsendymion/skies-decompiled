typedef signed int s32;
typedef unsigned int u32;

extern s32 current_battle_phase;
extern u32 battle_state[];

extern s32 battle_registry_resources_loaded(void);

/* Returns 1 unless the global mode is 7; in mode 7 it requires the
   battle_state+0x68 word clear and battle_registry_resources_loaded() ready (from battle_party_character_acting_task). */
s32 battle_mode_is_not_7(void) {
    switch (current_battle_phase) {
    case 7:
        /* battle_state + 0x68. */
        if (battle_state[0x1A] == 0 && battle_registry_resources_loaded() != 0) {
            return 1;
        }
        return 0;
    default:
        return 1;
    }
}
