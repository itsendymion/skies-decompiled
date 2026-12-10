typedef signed int s32;

/*
 * Returns the data size of archive directory record arg1 (0x20-byte records
 * from +0x08, size at record +0x18).
 */
s32 archive_member_size(s32 *arg0, s32 arg1) {
    return arg0[arg1 * 8 + 8];
}
