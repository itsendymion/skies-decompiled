typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

void ship_record_publish_wrapped_coordinates(void *state, void *record) {
    u8 *state_bytes = (u8 *)state;
    u8 *record_bytes = (u8 *)record;

    if ((*(u32 *)(record_bytes + 0x24) & 0x80) != 0) {
        if (*(s32 *)(record_bytes + 0x44) >= 0x8000) {
            *(s32 *)(record_bytes + 0x44) -= 0x10000;
        }
        if (*(s32 *)(record_bytes + 0x44) <= -0x8000) {
            *(s32 *)(record_bytes + 0x44) += 0x10000;
        }
        *(s32 *)(state_bytes + 0x44) = *(s32 *)(record_bytes + 0x44);
    }

    if ((*(u32 *)(record_bytes + 0x24) & 0x100) != 0) {
        if (*(s32 *)(record_bytes + 0x48) >= 0x8000) {
            *(s32 *)(record_bytes + 0x48) -= 0x10000;
        }
        if (*(s32 *)(record_bytes + 0x48) <= -0x8000) {
            *(s32 *)(record_bytes + 0x48) += 0x10000;
        }
        *(s32 *)(state_bytes + 0x48) = *(s32 *)(record_bytes + 0x48);
    }

    if ((*(u32 *)(record_bytes + 0x24) & 0x200) == 0) {
        return;
    }
    if (*(s32 *)(record_bytes + 0x4C) >= 0x8000) {
        *(s32 *)(record_bytes + 0x4C) -= 0x10000;
    }
    if (*(s32 *)(record_bytes + 0x4C) <= -0x8000) {
        *(s32 *)(record_bytes + 0x4C) += 0x10000;
    }
    *(s32 *)(state_bytes + 0x4C) = *(s32 *)(record_bytes + 0x4C);
}
