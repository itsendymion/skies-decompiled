typedef struct {
    char pad0[0x1c];
    unsigned int flags;
} BattleEffectDamageAndSetStatus400Record;

typedef struct {
    char pad0[0x24];
    void* sub;
} BattleEffectDamageAndSetStatus400Entry;

typedef struct {
    char pad0[0x46];
    short timer;
} BattleEffectDamageAndSetStatus400Sub;

extern BattleEffectDamageAndSetStatus400Entry* battle_piece_tasks[];
extern BattleEffectDamageAndSetStatus400Record* battle_members[];

extern void battle_effect_damage_member(void* arg0, short index);

void battle_effect_damage_and_set_status_400(void* arg0, short index) {
    BattleEffectDamageAndSetStatus400Record* record;

    record = battle_members[index];
    battle_effect_damage_member(arg0, index);

    if (((BattleEffectDamageAndSetStatus400Sub*)battle_piece_tasks[index]->sub)->timer != -1) {
        record->flags |= 0x400;
        record->flags &= ~1U;
        record->flags &= ~0x1000U;
    }
}
