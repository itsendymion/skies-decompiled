typedef struct {
    int field_0;
    void *field_4;
} ShipPcmStreamTakeAndStartEntry;

extern int ship_pcm_stream_take_index;
extern ShipPcmStreamTakeAndStartEntry ship_pcm_streams[1];
extern char ship_se_prepare_miss_message[];
extern char ship_se_preparing_message[];

extern void ship_diagnostic_format(char *, int);
extern int audio_stream_always_ready(void *);
extern void audio_stream_start_by_handle(void *);
extern void sound_request_stop_by_id(void *);

/* Takes the prepared PCM stream for sound `arg0` from the one-entry ring and
 * starts it; returns its handle, or 0 on a sequence mismatch. */
void *ship_pcm_stream_take_and_start(int arg0) {
    ShipPcmStreamTakeAndStartEntry *entry = &ship_pcm_streams[ship_pcm_stream_take_index];

    if (entry->field_0 != arg0) {
        /* "SE preparation sequence miss %d" */
        ship_diagnostic_format(ship_se_prepare_miss_message, arg0);
        return 0;
    }

    if (entry->field_4 != 0) {
        /* audio_stream_always_ready always returns 1 in retail: dead path */
        if (audio_stream_always_ready(entry->field_4) == 0) {
            sound_request_stop_by_id(entry->field_4);
            ship_diagnostic_format(ship_se_preparing_message, arg0);
            return 0;
        }
        audio_stream_start_by_handle(entry->field_4);
    }

    /* ring of one entry: the index always wraps to 0 */
    ship_pcm_stream_take_index++;
    if (ship_pcm_stream_take_index >= 1) {
        ship_pcm_stream_take_index = 0;
    }

    return entry->field_4;
}
