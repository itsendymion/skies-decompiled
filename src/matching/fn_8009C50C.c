typedef unsigned char u8;
typedef unsigned short u16;

/* Route callback installed by route_callback_task: returns bit 14 of the record's
 * halfword +0x10. */
int route_callback_bit14(void *arg0, u8 *arg1) {
    return (*(u16 *)(arg1 + 0x10) >> 14) & 1;
}
