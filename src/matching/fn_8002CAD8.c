typedef signed short s16;
typedef unsigned int u32;

typedef struct {
    char pad0[0xe];
    s16 field_e;
    char pad10[0xc];
    u32 flags_1c;
    char pad20[0x68];
    s16 field_88;
    char pad8a[0x8];
    s16 field_92;
    s16 field_94;
    s16 field_96;
    char pad98[0x8];
    s16 field_a0;
    s16 field_a2;
    char pad_a4[0x4c];
    s16 field_f0;
    s16 field_f2;
    s16 field_f4;
} BattleEffectClearStatusesKeepBoostsObj;

extern BattleEffectClearStatusesKeepBoostsObj *battle_members[];
extern void battle_record_zero_modifiers(BattleEffectClearStatusesKeepBoostsObj *obj);

void battle_effect_clear_statuses_keep_boosts(void *unused, s16 index) {
    BattleEffectClearStatusesKeepBoostsObj *obj;
    s16 flags;

    (void)unused;

    obj = battle_members[index];
    if (obj->flags_1c & 0x800u) {
        obj->flags_1c |= 0x02000000u;
    }
    obj->flags_1c &= ~0x00085e80u;

    flags = obj->field_e;
    obj->field_e &= ~0x100;
    battle_record_zero_modifiers(obj);

    if ((flags >> 2) & 1) {
        obj->field_e |= 0x4;
        obj->field_92 += obj->field_f0 / 2;
        obj->field_88 += obj->field_92;
    }

    if (flags & 0x8) {
        obj->field_e |= 0x8;
        obj->field_a0 += obj->field_f2 / 4;
        obj->field_94 += obj->field_a0;
        obj->field_a2 += obj->field_f4 / 4;
        obj->field_96 += obj->field_a2;
    }
}
