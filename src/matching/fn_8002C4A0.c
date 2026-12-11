typedef struct {
    char pad0[0x14];
    int value;
} BattleEffectDamageThenDefeatRecord;

typedef struct {
    char pad0[0x24];
    void* sub;
} BattleEffectDamageThenDefeatEntry;

typedef struct {
    char pad0[0x46];
    short timer;
} BattleEffectDamageThenDefeatSub;

extern BattleEffectDamageThenDefeatEntry* battle_piece_tasks[];
extern BattleEffectDamageThenDefeatRecord* battle_members[];

extern void battle_member_retire_defeated(short index);
extern void battle_effect_damage_member(void* arg0, short index);

void battle_effect_damage_then_defeat(void* arg0, short index) {
    BattleEffectDamageThenDefeatRecord* record;

    record = battle_members[index];
    battle_effect_damage_member(arg0, index);

    if (((BattleEffectDamageThenDefeatSub*)battle_piece_tasks[index]->sub)->timer != -1) {
        record->value = 0;
        battle_member_retire_defeated(index);
    }
}
