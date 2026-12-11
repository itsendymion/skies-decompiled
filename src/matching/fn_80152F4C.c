typedef struct ShipImpactSpellSpawnEffectEntry {
    void *field0;
} ShipImpactSpellSpawnEffectEntry;

extern char ship_impact_spell_se_error[];
extern ShipImpactSpellSpawnEffectEntry *ship_impact_spell_effects[];
extern void ship_diagnostic_format(char *arg0, int arg1);
extern void ship_numbered_effect_spawn(void *arg0, void *arg1, void *arg2);

/* Spawns the effect of impact-spell entry `index` (-1 = none) via ship_numbered_effect_spawn.
 * Indices above 0x18 are reported and fall back to entry 0. */
void ship_impact_spell_spawn_effect(int index, void *arg1, void *arg2) {
    if (index != -1) {
        if (index > 0x18) {
            /* "impact-spell SE selection error %d" */
            ship_diagnostic_format(ship_impact_spell_se_error, index);
            index = 0;
        }
        ship_numbered_effect_spawn(ship_impact_spell_effects[index]->field0, arg1, arg2);
    }
}
