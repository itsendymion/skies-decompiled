typedef signed short s16;
typedef struct BattleEffectSetStatus40000Record {
    s16 field_0;
    s16 field_2;
    char pad_4[0xA];
    s16 flags_E;
    char pad_10[0xC];
    int flags_1C;
} BattleEffectSetStatus40000Record;

typedef struct BattleEffectSetStatus40000Inner {
    char pad_0[0x3C];
    int field_3C;
} BattleEffectSetStatus40000Inner;

typedef struct BattleEffectSetStatus40000Outer {
    char pad_0[0x24];
    BattleEffectSetStatus40000Inner *inner_24;
} BattleEffectSetStatus40000Outer;

extern BattleEffectSetStatus40000Record *battle_members[];
extern BattleEffectSetStatus40000Outer *battle_piece_tasks[];

void battle_effect_set_status_40000(void *unused, s16 index) {
    BattleEffectSetStatus40000Record *record = battle_members[index];

    (void)unused;
    record->flags_E |= 0x200;
    record->flags_1C |= 0x40000;
    record->field_2 = battle_piece_tasks[index]->inner_24->field_3C;
    record->field_0 = record->field_2;
}
