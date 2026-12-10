typedef int s32;
typedef unsigned int u32;
typedef unsigned char u8;

extern u32 player_change_id;
extern u8 script_byte_variables[];

/*
 * Map the changed-player id player_change_id to a variant index 0..4 for
 * player_variant_records and mirror it into script_byte_variables[0x10].
 */
s32 player_variant_index(void) {
    s32 index;
    u32 value = player_change_id;

    /* Ids 0xC3B4..0xC544 (50100..50500) step by 100. */
    if (value == 0 || value == 0xC3B4) {
        index = 0;
    } else if (value == 0xC418) {
        index = 1;
    } else if (value == 0xC47C) {
        index = 2;
    } else if (value == 0xC4E0) {
        index = 3;
    } else if (value == 0xC544) {
        index = 4;
    } else {
        index = 0;
    }

    /* Always true. */
    if (index != -1) {
        script_byte_variables[0x10] = index;
    }

    return index;
}
