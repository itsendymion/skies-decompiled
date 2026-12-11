typedef struct ShipImpactSpellPcmNumberEntry {
    char pad0[5];
    signed char field5;
} ShipImpactSpellPcmNumberEntry;

extern char ship_impact_spell_effect_error[];
extern ShipImpactSpellPcmNumberEntry *ship_impact_spell_effects[];
extern void ship_diagnostic_format(char *arg0, int arg1);

/* Returns signed byte +5 of impact-spell entry `index` (the PCM file number
 * later passed to ship_pcm_stream_prepare). Over-range indices use entry 0. */
int ship_impact_spell_pcm_number(int index) {
    if (index > 0x18) {
        /* "impact-spell EFC selection error %d" */
        ship_diagnostic_format(ship_impact_spell_effect_error, index);
        index = 0;
    }
    return ship_impact_spell_effects[index]->field5;
}
