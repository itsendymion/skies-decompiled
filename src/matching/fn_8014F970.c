extern void ship_attachment_release(void* object);
extern void ship_pcm_stream_release_current(void);
extern void ship_multi_se_stop(void);

/* Releases what a ship-battle record still holds on a mode change: the timed
 * attachment in sub-state +0x95C, the current PCM stream and the multi-SE handle. */
void ship_record_release_on_mode_change(void* object) {
    ship_attachment_release((unsigned char*)object + 0x95C);
    ship_pcm_stream_release_current();
    ship_multi_se_stop();
}
