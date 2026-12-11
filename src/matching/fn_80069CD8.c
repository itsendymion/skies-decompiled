typedef signed char s8;
typedef signed short s16;
typedef unsigned int u32;

typedef struct BattleActionEffectUnless6100Inner {
    char pad0[0x3C];
    int word;
    char pad40[4];
    s16 value;
} BattleActionEffectUnless6100Inner;

typedef struct BattleActionEffectUnless6100Outer {
    char pad0[0x24];
    BattleActionEffectUnless6100Inner *inner;
} BattleActionEffectUnless6100Outer;

typedef struct BattleActionEffectUnless6100Record {
    char pad0[0x1C];
    u32 flags;
} BattleActionEffectUnless6100Record;

extern BattleActionEffectUnless6100Outer *battle_piece_tasks[];
extern BattleActionEffectUnless6100Record *battle_members[];

void battle_action_effect_unless_6100(int arg0, short index, int arg2, s8 value) {
    int slot = index;

    battle_piece_tasks[slot]->inner->word = -1;

    if (battle_members[slot]->flags & 0x6100) {
        battle_piece_tasks[slot]->inner->value = -1;
        return;
    }

    battle_piece_tasks[slot]->inner->value = value;
}
