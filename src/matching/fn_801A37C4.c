typedef unsigned char u8;

extern u8 lbl_8034717C[2];

/* Clears both memory-card channel flag bytes (see memory_card_service_channel). */
void memory_card_clear_channel_flags(void) {
    lbl_8034717C[1] = 0;
    lbl_8034717C[0] = 0;
}
