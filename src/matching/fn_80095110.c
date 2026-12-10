typedef signed int s32;
typedef unsigned short u16;
typedef unsigned char u8;

extern u8 *player_actor;

extern u8 *collision_resource_find(u16 first, u16 second);

s32 player_ground_yaw(void) {
    s32 result;
    u8 *state;
    u8 *link;
    u8 *entry;
    u8 *base_entry;
    u8 *offset;
    s32 base;

    result = -1;
    state = player_actor;
    if (state != 0) {
        link = *(u8 **)(state + 0x1B8);
        if (link != 0) {
            entry = collision_resource_find(*(u16 *)(link + 0x28),
                                *(u16 *)(link + 0x2A));
            if (entry != 0) {
                base_entry = *(u8 **)(entry + 0x24);
                if (base_entry != 0) {
                    base = *(s32 *)(base_entry + 4);
                } else {
                    base = 0;
                }

                offset = *(u8 **)(entry + 0x2C);
                result = base;
                if (offset != 0) {
                    result += *(s32 *)(offset + 4);
                }
                result &= 0xFFFF;
            }
        }
    }
    return result;
}
