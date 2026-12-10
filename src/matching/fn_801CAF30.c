typedef unsigned char u8;
typedef unsigned int u32;

extern u8 script_byte_variables[];
extern u32 event_flag_bits[];

/*
 * Clears the whole flag bitmap event_flag_bits (0x356 words) and the byte
 * table script_byte_variables (0x120 bytes).
 */
void flags_clear_all(void) {
    unsigned int i;

    for (i = 0; i < 0x356; i++) {
        event_flag_bits[i] = 0;
    }

    for (i = 0; i < 0x120; i++) {
        script_byte_variables[i] = 0;
    }
}
