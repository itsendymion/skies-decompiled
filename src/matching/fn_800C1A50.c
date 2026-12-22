typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;

extern u8 party_route[];
extern s8 script_byte_variables[];
extern s32 worldmap_encounter_area;
extern u8 *encounter_enemies_file;
extern u8 *encounter_rates_file;
extern u8 *encounter_data;
extern u8 *encounter_rates_block;
extern char encounter_pick_entry_message[];

extern void debug_print_compiled_out(const char *format, ...);

s32 encounter_pick_entry(void)
{
    s32 kind;
    u8 *entry;
    u8 *base;
    s32 changed;
    s32 value;

    if (*(s32 *)(party_route + 4) != 0x63) {
        entry = encounter_rates_file;
        base = encounter_enemies_file;
    } else {
        if (worldmap_encounter_area < 1 || worldmap_encounter_area > 0xF) {
            encounter_rates_block = 0;
            encounter_data = 0;
            return 0;
        }
        value = script_byte_variables[6];
        if (value == 0) {
            kind = 0;
        } else if (value == 1) {
            kind = 1;
        } else if (value == 2) {
            kind = 2;
        } else if (value == 3) {
            kind = 3;
        } else if (value == 4) {
            kind = 4;
        } else if (value == 5 || value == 7) {
            kind = 5;
        } else if (value == 6) {
            kind = 6;
        } else if (value == 0xC) {
            kind = 8;
        } else if ((value >= 8 && value <= 0xB) || (value >= 0xE && value <= 0x10)) {
            kind = 7;
        } else {
            debug_print_compiled_out(encounter_pick_entry_message);
        }
        kind = worldmap_encounter_area + kind * 0xF - 1;
        entry = encounter_rates_file + ((s32 *)(encounter_rates_file + 0x1C))[kind * 8];
        base = encounter_enemies_file + ((s32 *)(encounter_enemies_file - 4))[worldmap_encounter_area * 8];
    }

    if (entry != encounter_rates_block || base != encounter_data) {
        changed = 1;
    } else {
        changed = 0;
    }
    if (((s8 *)entry)[0] == 'D' && ((s8 *)entry)[1] == 'M' || *(u16 *)(entry + 2) == 0) {
        encounter_rates_block = 0;
        encounter_data = 0;
        return 0;
    }
    encounter_rates_block = entry;
    encounter_data = base;
    return changed;
}
