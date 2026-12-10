typedef unsigned char u8;
typedef unsigned int u32;

extern u8 event_flag_bits[];
extern void world_map_mark_cells_explored(u32 *output, u32 value);

int world_map_reveal_cells_under_ship(u32 value) {
    u32 output;

    if ((*(u32 *)(event_flag_bits + 0x88) & 4) == 0) {
        return 0;
    }

    world_map_mark_cells_explored(&output, value);
    return 1;
}
