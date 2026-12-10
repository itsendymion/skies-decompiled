typedef signed int s32;
typedef float f32;

typedef struct BattleState {
    char pad_00[0x1614];
    s32 value_1614;
} BattleState;

extern BattleState field_script_state;
extern f32 ship_battle_clock;

void ship_state_store_float_as_int(void) {
    field_script_state.value_1614 = (s32)ship_battle_clock;
}
