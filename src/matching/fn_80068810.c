typedef signed char s8;
typedef signed short s16;
typedef unsigned int u32;

typedef struct BattleActionEffectWithWeaponLevelInner {
    char pad0[0x3C];
    int word;
    char pad40[4];
    s16 value;
} BattleActionEffectWithWeaponLevelInner;

typedef struct BattleActionEffectWithWeaponLevelOuter {
    char pad0[0x24];
    BattleActionEffectWithWeaponLevelInner *inner;
} BattleActionEffectWithWeaponLevelOuter;

typedef struct BattleActionEffectWithWeaponLevelRecord {
    char pad0[0x1C];
    u32 flags;
} BattleActionEffectWithWeaponLevelRecord;

typedef struct BattleActionEffectWithWeaponLevelEntry {
    char pad0[0x06];
    s16 kind;
    char pad08[0x18];
} BattleActionEffectWithWeaponLevelEntry;

typedef struct BattleActionEffectWithWeaponLevelKind {
    char pad0[0x1C];
    s16 level;
    char pad1E[0x12];
} BattleActionEffectWithWeaponLevelKind;

extern BattleActionEffectWithWeaponLevelOuter *battle_piece_tasks[];
extern BattleActionEffectWithWeaponLevelRecord *battle_members[];
extern BattleActionEffectWithWeaponLevelEntry battle_command_records[];
extern const BattleActionEffectWithWeaponLevelKind magic_records[];

void battle_action_effect_with_weapon_level(short entry, short index, int mode, s8 value) {
    s16 level;
    int slot;
    const BattleActionEffectWithWeaponLevelKind *kind;

    switch (mode) {
    case 1:
        kind = magic_records + battle_command_records[entry].kind;
        level = kind->level;
        break;
    }
    slot = index;
    {
        battle_piece_tasks[slot]->inner->word = -1;

        if (battle_members[slot]->flags & 0x6100) {
            battle_piece_tasks[slot]->inner->value = -1;
        } else {
            battle_piece_tasks[slot]->inner->value = value;
        }

        if (battle_piece_tasks[slot]->inner->value == value) {
            battle_piece_tasks[slot]->inner->word = level;
        }
    }
}
