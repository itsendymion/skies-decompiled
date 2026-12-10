extern short battle_setup[];
extern int battle_event_ids[];

/* Maps the s16 at battle_setup[0] (the published previous route, -1 when
   none) through the int table battle_event_ids. Returns -1 for -1.
   Caller: battle_stv_family_base. */
int battle_previous_route_mapped(void) {
    short index = battle_setup[0];
    if (index == -1) {
        return -1;
    }
    return battle_event_ids[index];
}
