typedef unsigned char u8;
typedef unsigned short u16;

/* Update-table entry (field_camera_kind_updates[0/14/15]): sets motion mode word 7. */
void camera_update_set_mode7(u8 *arg0) {
    *(u16 *)(arg0 + 0x12c) = 7;
}
