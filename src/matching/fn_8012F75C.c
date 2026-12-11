typedef struct ShipPartyPanelCreateState {
    unsigned char pad[0x24];
    signed char *field_24;
} ShipPartyPanelCreateState;

extern void *task_layer4;
extern ShipPartyPanelCreateState *ship_party_panel;

ShipPartyPanelCreateState *task_set_task(void *arg0, void (*arg1)(void *));
void *arena_allocate_tracked(int size);
void ship_party_panel_task(void *arg0);

/* Creates the party slot panel task (callback ship_party_panel_task) and initialises
 * its 0x54-byte payload: hidden, then eight empty, hidden slots with no
 * category. */
void ship_party_panel_create(void) {
    int sentinel = -1;

    ship_party_panel = task_set_task(task_layer4, ship_party_panel_task);
    ship_party_panel->field_24 = arena_allocate_tracked(0x54);

    if (ship_party_panel != 0) {
        ship_party_panel->field_24[0] = 1;
    }

    if (ship_party_panel != 0) {
        ship_party_panel->field_24[1] = 0;
    }

    /* Per slot i: label +0x34+4i, hidden +2+i, category +0xA+i, value +0x14+4i. */
    *(void **)(ship_party_panel->field_24 + 0x34) = 0;
    ship_party_panel->field_24[2] = 1;
    ship_party_panel->field_24[0x0A] = sentinel;
    *(void **)(ship_party_panel->field_24 + 0x14) = 0;
    *(void **)(ship_party_panel->field_24 + 0x38) = 0;
    ship_party_panel->field_24[3] = 1;
    ship_party_panel->field_24[0x0B] = sentinel;
    *(void **)(ship_party_panel->field_24 + 0x18) = 0;
    *(void **)(ship_party_panel->field_24 + 0x3C) = 0;
    ship_party_panel->field_24[4] = 1;
    ship_party_panel->field_24[0x0C] = sentinel;
    *(void **)(ship_party_panel->field_24 + 0x1C) = 0;
    *(void **)(ship_party_panel->field_24 + 0x40) = 0;
    ship_party_panel->field_24[5] = 1;
    ship_party_panel->field_24[0x0D] = sentinel;
    *(void **)(ship_party_panel->field_24 + 0x20) = 0;
    *(void **)(ship_party_panel->field_24 + 0x44) = 0;
    ship_party_panel->field_24[6] = 1;
    ship_party_panel->field_24[0x0E] = sentinel;
    *(void **)(ship_party_panel->field_24 + 0x24) = 0;
    *(void **)(ship_party_panel->field_24 + 0x48) = 0;
    ship_party_panel->field_24[7] = 1;
    ship_party_panel->field_24[0x0F] = sentinel;
    *(void **)(ship_party_panel->field_24 + 0x28) = 0;
    *(void **)(ship_party_panel->field_24 + 0x4C) = 0;
    ship_party_panel->field_24[8] = 1;
    ship_party_panel->field_24[0x10] = sentinel;
    *(void **)(ship_party_panel->field_24 + 0x2C) = 0;
    *(void **)(ship_party_panel->field_24 + 0x50) = 0;
    ship_party_panel->field_24[9] = 1;
    ship_party_panel->field_24[0x11] = sentinel;
    *(void **)(ship_party_panel->field_24 + 0x30) = 0;
}
