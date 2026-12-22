typedef unsigned char u8;

extern u8 card_channel_busy[2];

/* Clears both memory-card channel flag bytes (see memory_card_service_channel). */
void memory_card_clear_channel_flags(void) {
    card_channel_busy[1] = 0;
    card_channel_busy[0] = 0;
}
