typedef struct {
    char pad0[0x8];
    short value;
    short inverse;
    char pad1[0x10];
    unsigned int flags;
} BattleEffectFillValueSetStatus4Record;

extern BattleEffectFillValueSetStatus4Record* battle_members[];

void battle_effect_fill_value_set_status_4(void* arg0, short index) {
    BattleEffectFillValueSetStatus4Record* record;

    record = battle_members[index];
    record->flags |= 4;
    record->inverse = 100 - record->value;
    record->value = 100;

    if (index < 4) {
        battle_members[index]->flags |= 0x00800000U;
    } else {
        battle_members[index]->flags |= 2;
    }
}
