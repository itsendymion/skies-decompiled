typedef struct Fn80155CD8Entry {
    int field_0;
    void *handle;
} Fn80155CD8Entry;

extern int ship_pcm_stream_prepare_index;
extern Fn80155CD8Entry ship_pcm_streams[1];

extern void sound_request_stop_by_id(void *);

int ship_pcm_stream_release_current(void)
{
    Fn80155CD8Entry *entry = &ship_pcm_streams[ship_pcm_stream_prepare_index];

    if (entry->handle != 0) {
        sound_request_stop_by_id(entry->handle);
        entry->handle = 0;
    }
}
