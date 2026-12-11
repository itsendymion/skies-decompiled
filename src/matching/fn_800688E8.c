typedef signed char s8;
typedef signed short s16;
typedef unsigned int u32;

typedef struct BattleActionHandlerMode2aInner {
    char pad_0[0x3c];
    int word;
    char pad_40[4];
    s16 value;
} BattleActionHandlerMode2aInner;

typedef struct BattleActionHandlerMode2aOuter {
    char pad_0[0x24];
    BattleActionHandlerMode2aInner* inner;
} BattleActionHandlerMode2aOuter;

typedef struct BattleActionHandlerMode2aRecord {
    char pad_0[0x1c];
    u32 flags;
} BattleActionHandlerMode2aRecord;

extern BattleActionHandlerMode2aOuter* battle_piece_tasks[];
extern BattleActionHandlerMode2aRecord* battle_members[];

/*
 * Battle action handler for mode 0x2A (battle_action_handlers entry 42): clear
 * the damage marker and store `value` as the effect, or -1 when the
 * target record's flags contain 0x6100.
 */
void battle_action_handler_mode_2a(int arg0, short index, int arg2, s8 value) {
    int slot = index;

    battle_piece_tasks[slot]->inner->word = -1;

    if (battle_members[slot]->flags & 0x6100) {
        battle_piece_tasks[slot]->inner->value = -1;
        return;
    }

    battle_piece_tasks[slot]->inner->value = value;
}
