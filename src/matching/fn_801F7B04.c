typedef unsigned char u8;
typedef signed int s32;

typedef struct BattleRouteState {
    u8 pad_0000[0x1580];
    s32 field_1580;
} BattleRouteState;

extern BattleRouteState field_script_state;

void script_set_variable15(s32 value) {
    field_script_state.field_1580 = value;
}
