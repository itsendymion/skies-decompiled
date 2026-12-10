typedef signed int s32;

/* Stores two words at record +0x00/+0x04. */
void sequence_panel_node_set_words(s32 *arg0, s32 arg1, s32 arg2) {
    arg0[0] = arg1;
    arg0[1] = arg2;
}
