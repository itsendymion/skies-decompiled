typedef struct {
    int field_0;
    void *field_4;
} ShipPcmStreamPrepareEntry;

typedef struct {
    int words[5];
    char byte_14;
} ShipPcmStreamPrepareSoundPath;

extern int ship_pcm_stream_prepare_index;
extern ShipPcmStreamPrepareEntry ship_pcm_streams[1];
extern ShipPcmStreamPrepareSoundPath ship_pcm_stream_path;
extern char ship_pcm_handle_error[];

extern void *audio_stream_request_mode1_large(int, int, int, int, int, int, ShipPcmStreamPrepareSoundPath *);
extern void sound_request_stop_by_id(void *);
extern void fn_8025CCF8(char *, ...);

/* Prepares the PCM stream "/SOUND/f71000NNs.p04" (NN = arg0 % 100) in the
 * one-entry ring, replacing any previous handle. Returns 1 on success. */
int ship_pcm_stream_prepare(int arg0) {
    ShipPcmStreamPrepareSoundPath path;
    ShipPcmStreamPrepareEntry *entry = &ship_pcm_streams[ship_pcm_stream_prepare_index];

    path.words[0] = ship_pcm_stream_path.words[0];
    path.words[1] = ship_pcm_stream_path.words[1];
    path.words[2] = ship_pcm_stream_path.words[2];
    path.words[3] = ship_pcm_stream_path.words[3];
    path.words[4] = ship_pcm_stream_path.words[4];
    path.byte_14 = ship_pcm_stream_path.byte_14;

    if (entry->field_4 != 0) {
        sound_request_stop_by_id(entry->field_4);
        entry->field_4 = 0;
    }

    entry->field_0 = arg0;

    /* overwrite the two digits after "/SOUND/f71000" */
    ((char *)&path)[13] = ((arg0 % 100) / 10) + '0';
    ((char *)&path)[14] = (arg0 % 10) + '0';

    entry->field_4 = audio_stream_request_mode1_large(2, 0x5622, 2, 0, 0, 0, &path);
    if (entry->field_4 == 0) {
        /* printf: "sndPCMReq handle unavailable %s" */
        fn_8025CCF8(ship_pcm_handle_error, &path);
        return 0;
    }

    ship_pcm_stream_prepare_index++;
    if (ship_pcm_stream_prepare_index >= 1) {
        ship_pcm_stream_prepare_index = 0;
    }

    return 1;
}
