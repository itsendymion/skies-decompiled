typedef signed int s32;

extern void reset_button_track(void);
extern s32 fn_80248708(s32, void *, void *);
extern s32 memory_card_map_status(s32 status);

s32 memory_card_probe_status(s32 arg0) {
    s32 status;
    reset_button_track();

    while ((status = fn_80248708(arg0, 0, 0)) == -1) {
    }

    return memory_card_map_status(status);
}
