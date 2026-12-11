typedef signed char s8;
typedef signed short s16;

typedef struct BattleActionHandlerMode27Inner {
    char pad[0x44];
    s16 value;
} BattleActionHandlerMode27Inner;

typedef struct BattleActionHandlerMode27Outer {
    char pad[0x24];
    BattleActionHandlerMode27Inner* inner;
} BattleActionHandlerMode27Outer;

extern BattleActionHandlerMode27Outer* battle_piece_tasks[];
extern unsigned char battle_command_records[];
extern unsigned char battle_slots[];

/*
 * Battle action handler for mode 0x27 (battle_action_handlers entry 39): store
 * `value` as the effect and set the target's hit flag and status state.
 */
void battle_action_handler_mode_27(int arg0, short index, int arg2, s8 value) {
    int slot = index;
    BattleActionHandlerMode27Inner* inner = battle_piece_tasks[slot]->inner;

    inner->value = value;
    /* Party-slot hit flag and status state (as battle_action_damage). */
    battle_command_records[slot * 0x20 + 8] = 1;
    battle_slots[slot * 0x10 + 8] = 1;
}
