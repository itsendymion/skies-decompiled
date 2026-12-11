typedef struct ShipSmodeEnabledEffectNumberEntry {
    void *field0;
    signed char field4;
} ShipSmodeEnabledEffectNumberEntry;

extern ShipSmodeEnabledEffectNumberEntry *ship_smode_records[];
extern char ship_smode_error[];
extern void ship_diagnostic_format(char *message, int index);

/* Returns the effect number of "smode" entry `index` when its enable byte
 * (+4) is set, else 0. Over-range indices are reported and return 0. */
void *ship_smode_enabled_effect_number(int index) {
    void *result = 0;
    ShipSmodeEnabledEffectNumberEntry *entry;

    if (index > 0x1a) {
        ship_diagnostic_format(ship_smode_error, index);
        return 0;
    }

    entry = ship_smode_records[index];
    if (entry->field4 != 0) {
        result = entry->field0;
    }

    return result;
}
