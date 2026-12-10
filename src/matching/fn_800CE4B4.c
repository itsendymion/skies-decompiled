typedef struct Entry {
    unsigned char pad[0x10];
    void* value;
    unsigned char tail[0xC];
} Entry;

extern unsigned char script_byte_variables[];
extern Entry bridge_ship_records[];

/* Returns 1 when the current ship slot (script_byte_variables[6]) has a bridge
 * script in bridge_ship_records (+0x10); ship_menu_reset_for_mode reports "NoBridge" on 0.
 * The slot is not bounds-checked. */
int field_ship_has_bridge_script(void) {
    signed char index = script_byte_variables[6];
    int value = (int)bridge_ship_records[index].value;
    int negative = -value;
    return ((unsigned int)(value | negative)) >> 31;
}
