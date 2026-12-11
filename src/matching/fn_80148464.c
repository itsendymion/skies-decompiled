typedef unsigned char u8;
typedef unsigned short u16;
typedef int s32;

typedef struct ShipScriptCopyBytePairsEntry {
    u16 first;
    u16 second;
} ShipScriptCopyBytePairsEntry;

typedef struct ShipScriptCopyBytePairsValues {
    s32 index;
    u8 first[8];
    u8 second[8];
} ShipScriptCopyBytePairsValues;

extern ShipScriptCopyBytePairsEntry *ship_scene_buffer;
extern char ship_script_byte_pairs_error[];
extern void debug_print_compiled_out(char *format, ...);

void ship_script_copy_byte_pairs(ShipScriptCopyBytePairsValues *values)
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
