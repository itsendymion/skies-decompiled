typedef unsigned char u8;
typedef unsigned int u32;

extern u8 battle_state[];

void rumble_apply_packet(u32 arg0, void *arg1);

/*
 * End of the callback-task queue dispatch: apply the deferred
 * rumble packet (rumble_apply_packet) when flags 0x200000 and 0x100000 are
 * both set, then clear the packet's rumble level byte. Always returns 1.
 */
int battle_rumble_packet_flush(void) {
    u8 *base = battle_state;
    u32 flags = *(u32 *)(base + 0x6C);

    if ((flags & 0x200000) && (flags & 0x100000)) {
        rumble_apply_packet(*(u32 *)(base + 0x168), base + 0x16C);
        *(u32 *)(base + 0x6C) &= ~0x200000;
    }

    battle_state[0x16E] = 0;
    return 1;
}
