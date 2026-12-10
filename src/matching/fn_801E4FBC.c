typedef unsigned int u32;

/* Returns 1 when the colour's top byte is not 0xFF (translucent), else 0. */
int colour_is_translucent(u32 value) {
    u32 high = value >> 24;

    return ((0xFF - high) | (high - 0xFF)) >> 31;
}
