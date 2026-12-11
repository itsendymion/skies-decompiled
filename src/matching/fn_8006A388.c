typedef signed char s8;
typedef signed short s16;
typedef unsigned int u32;

typedef struct BattleActionEffectUnless2100Inner {
    char pad_00[0x3C];
    int word_3C;
    char pad_40[4];
    s16 value_44;
} BattleActionEffectUnless2100Inner;

typedef struct BattleActionEffectUnless2100Outer {
    char pad_00[0x24];
    BattleActionEffectUnless2100Inner *inner_24;
} BattleActionEffectUnless2100Outer;

typedef struct BattleActionEffectUnless2100Record {
    char pad_00[0x1C];
    u32 flags_1C;
} BattleActionEffectUnless2100Record;

extern BattleActionEffectUnless2100Outer *battle_piece_tasks[];
extern BattleActionEffectUnless2100Record *battle_members[];

void battle_action_effect_unless_2100(int arg0, short index, int arg2, s8 value) {
    int slot = index;

    battle_piece_tasks[slot]->inner_24->word_3C = -1;
    if (battle_members[slot]->flags_1C & 0x2100) {
        battle_piece_tasks[slot]->inner_24->value_44 = -1;
        return;
    }
    battle_piece_tasks[slot]->inner_24->value_44 = value;
}
