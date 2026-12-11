typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;

typedef struct ShipLevelLookupTableBuildEntry {
    s16 index_00;
    s16 offset_02;
    s16 span_04;
} ShipLevelLookupTableBuildEntry;

extern ShipLevelLookupTableBuildEntry *ship_camera_step_codes;
extern s16 ship_level_boundaries[];

extern ShipLevelLookupTableBuildEntry *arena_allocate_tracked(s32 size);

void ship_level_lookup_table_build(void)
{
    s16 index = 0;
    s32 low;
    s32 high;
    s16 *ranges;
    s32 i;

    ship_camera_step_codes = arena_allocate_tracked(0xBF4);
    ranges = ship_level_boundaries;
    low = ranges[0];
    high = ranges[1];
    for (i = 0; i < 0x1FE; i++) {
        if (i >= high) {
            ranges++;
            low = ranges[0];
            high = ranges[1];
            index++;
        }
        ship_camera_step_codes[i].offset_02 = (s16)i - low;
        ship_camera_step_codes[i].span_04 = (s16)high - low;
        ship_camera_step_codes[i].index_00 = index;
    }
}
