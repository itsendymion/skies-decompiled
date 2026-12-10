extern void** ship_smode_records[];
extern void ship_numbered_effect_spawn(void* object, void* second, void* third);

/* Spawns the effect of "smode" entry `index` via ship_numbered_effect_spawn (no range check). */
void ship_smode_effect_spawn(int index, void* second, void* third) {
    ship_numbered_effect_spawn(*ship_smode_records[index], second, third);
}
