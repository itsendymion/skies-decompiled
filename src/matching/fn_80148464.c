typedef unsigned char u8;
typedef unsigned short u16;
typedef int s32;

typedef struct Fn80148464Entry {
    u16 first;
    u16 second;
} Fn80148464Entry;

typedef struct Fn80148464Values {
    s32 index;
    u8 first[8];
    u8 second[8];
} Fn80148464Values;

extern Fn80148464Entry *ship_scene_buffer;
extern char ship_script_byte_pairs_error[];
extern void debug_print_compiled_out(char *format, ...);

void ship_script_copy_byte_pairs(Fn80148464Values *values)
{
    s32 i;

    if (values->index > 0xEF8) {
        debug_print_compiled_out(ship_script_byte_pairs_error);
    }

    for (i = 0; i < 8; i++) {
        ship_scene_buffer[values->index + i].first = values->second[i];
        ship_scene_buffer[values->index + i].second = values->first[i];
    }
}
