typedef signed short s16;

/* Sets a panel record's animation state (+0x46) and timer (+0x44). */
void panel_record_set_animation_state(s16 *arg0, s16 arg1, s16 arg2) {
    arg0[0x23] = arg1;
    arg0[0x22] = arg2;
}
