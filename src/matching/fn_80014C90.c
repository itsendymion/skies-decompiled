extern void* battle_members[];

/* Returns mask & flags_1C of battle actor battle_members[index], or 0 for
   index >= 12 (negative indices are not rejected). */
unsigned int battle_slot_status_bits(signed char index, unsigned int mask) {
    if (index < 12) {
        /* +0x1C: actor flag word */
        unsigned int flags = *(unsigned int*)((unsigned char*)battle_members[index] + 0x1C);
        return mask & flags;
    }
    return 0;
}
