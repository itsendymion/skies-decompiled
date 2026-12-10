/*
 * Returns the current value (+0x08) of track arg1 of an interpolation set
 * (tracks pointer at +0x18, 0x5C-byte tracks). No bounds check.
 */
float interp_track_value(int *arg0, int arg1) {
    int offset = arg1 * 0x5c;
    char *base = (char *)arg0[6];

    return *(float *)(base + offset + 8);
}
