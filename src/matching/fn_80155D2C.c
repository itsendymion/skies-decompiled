typedef struct {
    int field_0;
    void *field_4;
} ShipPcmStreamSlotResetEntry;

extern int ship_pcm_stream_take_index;
extern int ship_pcm_stream_prepare_index;
extern ShipPcmStreamSlotResetEntry ship_pcm_streams[1];
extern void *memset(void *dest, int value, unsigned long count);

void ship_pcm_stream_slot_reset(void) {
    ShipPcmStreamSlotResetEntry *entry;

    memset(ship_pcm_streams, 0, sizeof(ship_pcm_streams));
    ship_pcm_stream_prepare_index = 0;
    ship_pcm_stream_take_index = 0;
    ship_pcm_streams[ship_pcm_stream_prepare_index].field_0 = -1;
    entry = &ship_pcm_streams[ship_pcm_stream_prepare_index];
    entry->field_4 = 0;
}
