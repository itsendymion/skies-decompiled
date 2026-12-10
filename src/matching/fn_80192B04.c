typedef unsigned int u32;
typedef unsigned char u8;
typedef struct GridEntry {
    u32 field0, bitmap_index, field8;
} GridEntry;
typedef struct GridMapEntry {
    u32 fields[9];
    int key;
} GridMapEntry;
extern GridEntry panel_labels[];
extern GridMapEntry discovery_entries[];
extern u32 event_flag_bits[];
extern char menu_page_records[];
static inline int selection_mode(void)
{
    int result = 0;
    switch (*(int *)(menu_page_records + 0x70C)) {
    case 0:
        result = 0;
        break;
    case 1:
        result = 1;
        break;
    }
    return result;
}
static inline int find_grid_index(int key)
{
    int i, result;
    /* A successful lookup skips the exhausted-search fallback. Every failed
     * search finishes with i == 88, so result is initialized on every path. */
    for (i = 0; i < 88; i++) {
        if (discovery_entries[i].key == key) {
            result = i;
            goto found;
        }
    }
    if (i == 88)
        result = 0;
found:
    return result;
}
static inline u8 bitmap_is_set(u32 bit)
{
    return (event_flag_bits[bit >> 5] & (1U << (bit & 31))) != 0;
}
int field_menu_list_has_two_found(void)
{
    int selected = selection_mode();
    int found = 0;
    int i;
    switch (selected) {
    case 0:
        for (i = 0; i < 24; i++) {
            if ((bitmap_is_set(panel_labels[i].bitmap_index) & 1U) != 0) {
                if (found == 1)
                    return 1;
                found = 1;
            }
        }
        break;
    case 1:
        for (i = 0; i < 88; i++) {
            if (event_flag_bits[(u32)(find_grid_index(i) + 0xB54) >> 5] &
                (1U << ((find_grid_index(i) + 0xB54) & 31))) {
                if (found == 1)
                    return 1;
                found = 1;
            }
        }
        break;
    }
    return 0;
}
