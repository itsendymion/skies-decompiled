typedef struct ShipPartyMenuEnterOnceState {
    char pad_000[0x102];
    unsigned char flag_102;
} ShipPartyMenuEnterOnceState;

extern void *ship_party_menu_caller;
extern int lbl_80347290;
extern int lbl_8034728C;
extern char ship_party_menu_handle;
extern ShipPartyMenuEnterOnceState script_byte_variables;

extern void ship_party_menu_open(void *);

/*
 * Script command (script_op_ship_party_menu_enter): when no handle is installed, installs
 * ship_party_menu_handle as the handle and raises lbl_80347290 / lbl_8034728C.
 */
void ship_party_menu_enter_once(void) {
    if (ship_party_menu_caller == 0 && lbl_80347290 == 0) {
        ship_party_menu_open(&ship_party_menu_handle);
        script_byte_variables.flag_102 = 0;
        lbl_80347290 = 1;
        lbl_8034728C = 1;
    }
}
