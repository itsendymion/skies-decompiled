typedef unsigned int u32;

typedef struct GridMapEntry {
    u32 field_00[9];
    int key_24;
} GridMapEntry;

extern GridMapEntry discovery_entries[];

int discovery_index_for_grid_position(int key)
{
    int index;

    for (index = 0; index < 88; index++) {
        if (discovery_entries[index].key_24 == key) {
            return index;
        }
    }
    if (index == 88) {
        key = 0;
    }
    return key;
}
