typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned short u16;

typedef struct PanelRecordIsAnimatingRecord {
    u8 pad0[0x46];
    u16 flags;
} PanelRecordIsAnimatingRecord;

/*
 * Returns 1 when the u16 at +0x46 is nonzero, 0 when it is zero or the record
 * is null. Callers wait for it to reach zero (busy/remaining-time counter).
 */
s32 panel_record_is_animating(PanelRecordIsAnimatingRecord *arg0) {
    u32 value;

    if (arg0 == 0) {
        return 0;
    }
    /* Branch-free (v != 0): the sign bit of (-v | v). */
    value = arg0->flags;
    return (s32)(((-value) | value) >> 31);
}
