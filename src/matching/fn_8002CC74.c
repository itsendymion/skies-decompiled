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
} BattleEffectHandlerKind26Obj;

extern BattleEffectHandlerKind26Obj* battle_members[];
extern void battle_record_zero_modifiers(BattleEffectHandlerKind26Obj* obj);
extern void battle_record_recompute_derived_stats(BattleEffectHandlerKind26Obj* obj);

/*
 * Effect handler for kind 26 of battle_effect_handlers, called by
 * battle_effect_apply as handler(effect, target). Clears status modifiers and sets each
 * of the six +0xA0 modifiers to -base/4 (flag 0x80000), then recomputes.
 */
void battle_effect_handler_kind_26(void* unused, short index) {
    BattleEffectHandlerKind26Obj* obj;
    int delta;

    (void)unused;

    obj = battle_members[index];
    battle_record_zero_modifiers(obj);
    obj->flags &= ~0x8;
    obj->flags &= ~0x4;
    obj->flags2 &= ~0x00100000u;
    obj->flags2 &= ~0x00200000u;
    obj->flags2 &= ~0x00000400u;

    if (obj->flags2 & 0x01000000u) {
        obj->flags2 &= ~0x01000000u;
        obj->flags &= ~0x200;
        obj->flags2 &= ~0x00040000u;
        obj->field_2 = 0;
        obj->field_0 = 0;
    }

    /* The 0x4/0x8 clears below repeat the ones above (retail). */
    obj->flags |= 0x100;
    obj->flags &= ~0x4;
    obj->flags &= ~0x8;
    obj->flags2 |= 0x00080000u;

    /* Modifiers +0xA0 were just zeroed: each becomes -base/4. */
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
