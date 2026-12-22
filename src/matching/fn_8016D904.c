typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

extern s8 script_byte_variables[];
extern u32 event_flag_bits[];
extern char world_map_set_explored_grid_message1[];
extern char world_map_set_explored_grid_message2[];

extern void debug_print_compiled_out(char *format, ...);
extern void world_map_transfer_explored_cells(u32 index, s32 current, u32 *words);

void world_map_set_explored_grid(u32 index)
{
    u32 words[6];
    s32 current;
    s32 i;
    u32 set;

    current = script_byte_variables[0x30];
    if (current == 0 && index == 0) {
        i = 0;
        do {
            event_flag_bits[(u32)(0x520 + i) >> 5] &= ~(1U << ((u32)(0x520 + i) & 0x1F));
            i++;
        } while (i < 0xA8);
        return;
    }
    if ((u32)current >= index) {
        debug_print_compiled_out(world_map_set_explored_grid_message1, current, index);
        return;
    }
    if (index >= 3) {
        debug_print_compiled_out(world_map_set_explored_grid_message2, index);
        return;
    }
    i = 0;
    do {
        set = event_flag_bits[(u32)(0x520 + i) >> 5] & (1U << ((u32)(0x520 + i) & 0x1F));
        set = (u32)(-set | set) >> 31;
        if (set) {
            words[i / 32] |= 1 << (i % 32);
        } else {
            words[i / 32] &= ~(1 << (i % 32));
        }
        i++;
    } while (i < 0xA8);
    i = 0;
    do {
        event_flag_bits[(u32)(0x520 + i) >> 5] &= ~(1U << ((u32)(0x520 + i) & 0x1F));
        i++;
    } while (i < 0xA8);
    world_map_transfer_explored_cells(index, current, words);
    script_byte_variables[0x30] = index;
}
