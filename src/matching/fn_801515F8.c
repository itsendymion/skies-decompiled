typedef signed int s32;
typedef unsigned char u8;

/* Stores the five reference pointers passed by ship_camera_slot_setup at +0x154..+0x164.
 * The a1/a2 and a3/a4 pairs land in swapped address order. */
void ship_camera_track_store_references(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    *(s32 *)(arg0 + 0x154) = arg2;
    *(s32 *)(arg0 + 0x158) = arg1;
    *(s32 *)(arg0 + 0x160) = arg3;
    *(s32 *)(arg0 + 0x15c) = arg4;
    *(s32 *)(arg0 + 0x164) = arg5;
}
