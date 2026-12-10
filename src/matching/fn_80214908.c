typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

void ship_route_warp_to_name(u8 *payload);

s32 script_op_ship_route_warp_to_name(u32 flags, u8 *state) {
    u8 **cursor = (u8 **)(state + 0x1C);

    if ((flags & 1) != 0) {
        u8 *record = *cursor;
        u8 *offset_field = record + 4;
        u32 payload_offset = *(u32 *)(record + 4);

        *cursor = offset_field + 4;
        ship_route_warp_to_name(offset_field + payload_offset);
        return 0;
    }
    return 1;
}
