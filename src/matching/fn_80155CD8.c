typedef struct ShipPcmStreamReleaseCurrentEntry {
    int field_0;
    void *handle;
} ShipPcmStreamReleaseCurrentEntry;

extern int ship_pcm_stream_prepare_index;
extern ShipPcmStreamReleaseCurrentEntry ship_pcm_streams[1];

extern void sound_request_stop_by_id(void *);

int ship_pcm_stream_release_current(void)
{
    ShipPcmStreamReleaseCurrentEntry *entry = &ship_pcm_streams[ship_pcm_stream_prepare_index];

    if (entry->handle != 0) {
        sound_request_stop_by_id(entry->handle);
        entry->handle = 0;
    }
}
