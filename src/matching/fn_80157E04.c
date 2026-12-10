typedef unsigned char u8;

extern u8 * ship_channel_flags;

/*
 * Stores four bytes for (table, record) in the 0x200-byte grid ship_channel_flags:
 * each table owns a 16-byte row, each record a byte pair in both 8-byte halves.
 */
void ship_grid_store_four_bytes(int arg0, int arg1, u8 arg2, u8 arg3, u8 arg4, u8 arg5) {
    u8 *base = ship_channel_flags;
    int row;
    int column;

    if (base == 0) {
        return;
    }

    row = arg0 << 4;
    column = arg1 << 1;

    base[row + column] = arg2;
    ship_channel_flags[row + column + 1] = arg3;
    ship_channel_flags[row + column + 8] = arg4;
    ship_channel_flags[row + column + 9] = arg5;
}
