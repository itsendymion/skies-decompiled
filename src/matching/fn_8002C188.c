typedef signed short s16;

extern void battle_effect_damage_member(void *object, s16 index);

void battle_effect_damage_forward_a(void *object, s16 index) {
    battle_effect_damage_member(object, index);
}
