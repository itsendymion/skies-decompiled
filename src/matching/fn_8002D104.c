typedef struct {
    short field_0;
    short field_2;
    char pad4[0xa];
    short flags;
    char pad10[0xc];
    unsigned int flags2;
    char pad20[0x80];
    short field_a0[6];
    char padac[0x46];
    short field_f2[6];
} BattleEffectHandlerKind17Obj;

extern BattleEffectHandlerKind17Obj* battle_members[];
extern void battle_record_zero_modifiers(BattleEffectHandlerKind17Obj* obj);
extern void battle_record_recompute_derived_stats(BattleEffectHandlerKind17Obj* obj);
extern void battle_effect_damage_member(void* arg0, short index);

/*
 * Effect handler for kind 17 of battle_effect_handlers, called by
 * battle_effect_apply as handler(effect, target). Clears the kind 20/21 bonuses (keeping the
 * kind-26 penalty), then applies the kind-0 effect (battle_effect_damage_member).
 */
void battle_effect_handler_kind_17(void* arg0, short index) {
    BattleEffectHandlerKind17Obj* obj;
    unsigned int flags2;
    int delta;

    obj = battle_members[index];
    flags2 = obj->flags2;
    if ((flags2 & 0x00100000u) || (flags2 & 0x00200000u)) {
        battle_record_zero_modifiers(obj);
    }

    /* Kind-26 penalty still active: re-apply it after the reset. */
    if (obj->flags2 & 0x00080000u) {
        battle_record_zero_modifiers(obj);
        delta = obj->field_f2[0] / 4;
        obj->field_a0[0] -= delta;
        delta = obj->field_f2[1] / 4;
        obj->field_a0[1] -= delta;
        delta = obj->field_f2[2] / 4;
        obj->field_a0[2] -= delta;
        delta = obj->field_f2[3] / 4;
        obj->field_a0[3] -= delta;
        delta = obj->field_f2[4] / 4;
        obj->field_a0[4] -= delta;
        delta = obj->field_f2[5] / 4;
        obj->field_a0[5] -= delta;
        battle_record_recompute_derived_stats(obj);
    }

    obj->flags &= ~0x8;
    obj->flags &= ~0x4;
    obj->flags &= ~0x200;
    obj->flags2 &= ~0x00100000u;
    obj->flags2 &= ~0x00200000u;
    obj->flags2 &= ~0x00040000u;
    obj->field_2 = 0;
    obj->field_0 = 0;
    battle_effect_damage_member(arg0, index);
}
