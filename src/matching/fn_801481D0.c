typedef struct ShipPartyMenuEnterOnceState {
    char pad_000[0x102];
    unsigned char flag_102;
} ShipPartyMenuEnterOnceState;

extern void *ship_party_menu_caller;
extern int ship_party_menu_active;
extern int ship_orders_pending;
extern char ship_party_menu_handle;
extern ShipPartyMenuEnterOnceState script_byte_variables;

extern void ship_party_menu_open(void *);

/*
 * Script command (script_op_ship_party_menu_enter): when no handle is installed, installs
 * ship_party_menu_handle as the handle and raises ship_party_menu_active / ship_orders_pending.
 */
void ship_party_menu_enter_once(void) {
    if (ship_party_menu_caller == 0 && ship_party_menu_active == 0) {
        ship_party_menu_open(&ship_party_menu_handle);
        script_byte_variables.flag_102 = 0;
        ship_party_menu_active = 1;
        ship_orders_pending = 1;
    }
}
