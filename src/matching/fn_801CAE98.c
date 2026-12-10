typedef unsigned char u8;
typedef unsigned int u32;

extern u8 script_byte_variables[];
extern u32 event_flag_bits[];

/*
 * After a save-state restore (save_restore_game_from_image), clears words 0x3A..0x3F of
 * the flag bitmap event_flag_bits and bytes 0x80..0x11E of script_byte_variables.
 */
void flags_clear_not_kept_by_save(void) {
    int i;
    u32 zero = 0;

    event_flag_bits[0x3A] = zero;
    event_flag_bits[0x3B] = zero;
    event_flag_bits[0x3C] = zero;
    event_flag_bits[0x3D] = zero;
    event_flag_bits[0x3E] = zero;
    event_flag_bits[0x3F] = zero;

    /* The last byte, 0x11F, is not cleared. */
    for (i = 0x80; i < 0x11F; i++) {
        script_byte_variables[i] = 0;
    }
}
