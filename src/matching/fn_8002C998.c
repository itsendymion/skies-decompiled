typedef signed short s16;
typedef unsigned int u32;

typedef struct BattleEffectFillValueSetStatus3Record {
    char pad_00[0x8];
    s16 value_08;
    s16 delta_0A;
    char pad_0C[0x10];
    u32 flags_1C;
} BattleEffectFillValueSetStatus3Record;

extern BattleEffectFillValueSetStatus3Record *battle_members[];

void battle_effect_fill_value_set_status_3(void *context, s16 index) {
    BattleEffectFillValueSetStatus3Record *record;

    (void)context;
    record = battle_members[index];
    record->flags_1C |= 2;
    record->flags_1C |= 1;
    record->delta_0A = 100 - record->value_08;
    record->value_08 = 100;
}
