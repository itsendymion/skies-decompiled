typedef struct ShipImpactSpellEffectNumberEntry {
    int field0;
} ShipImpactSpellEffectNumberEntry;

extern char ship_impact_spell_effect_error[];
extern ShipImpactSpellEffectNumberEntry *ship_impact_spell_effects[];
extern void ship_diagnostic_format(char *arg0, int arg1);

/* Returns the effect number (word +0) of impact-spell entry `index`.
 * Over-range indices are reported and use entry 0. */
int ship_impact_spell_effect_number(int index) {
    if (index > 0x18) {
        ship_diagnostic_format(ship_impact_spell_effect_error, index);
        index = 0;
    }
    return ship_impact_spell_effects[index]->field0;
}
