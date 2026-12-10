typedef signed int s32;

typedef struct Fn8007833CState {
    s32 state;
    char pad_04[0x1C];
} Fn8007833CState;

extern Fn8007833CState battle_command_records[];
extern s32 battle_turn_slot;

s32 battle_selected_command_state(void) {
    return battle_command_records[battle_turn_slot].state;
}
