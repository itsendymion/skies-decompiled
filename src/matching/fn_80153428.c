typedef struct ShipSmodeEffectNumberEntry {
    void *field0;
} ShipSmodeEffectNumberEntry;

extern ShipSmodeEffectNumberEntry *ship_smode_records[];
extern ShipSmodeEffectNumberEntry *ship_smode_effects[];
extern char ship_smode_error[];
extern void ship_diagnostic_format(char *message, int index);

/* Returns the effect number of "smode" entry `index`; smode 4 selects from
 * the 7-entry sub-table ship_smode_effects by `tableIndex` instead. */
void *ship_smode_effect_number(int index, int tableIndex) {
    if (index > 0x1a) {
        ship_diagnostic_format(ship_smode_error, index);
        return 0;
    }

    if (index == 4) {
        return ship_smode_effects[tableIndex]->field0;
    }

    return ship_smode_records[index]->field0;
}
