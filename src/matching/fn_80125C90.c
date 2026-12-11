typedef unsigned char u8;

typedef struct ShipSelectorResourcesFreeRecord {
    void *first;
    void *second;
    u8 *nested;
    void *optional;
} ShipSelectorResourcesFreeRecord;

extern void arena_free_list0_clone(void *pointer);
extern void *memset(void *destination, int value, unsigned int size);

void ship_selector_resources_free(ShipSelectorResourcesFreeRecord *record) {
    if (record != 0) {
        u8 *nested;

        arena_free_list0_clone(record->first);
        arena_free_list0_clone(record->second);
        if (record->optional != 0) {
            arena_free_list0_clone(record->optional);
        }

        nested = record->nested;
        if (nested != 0) {
            memset(nested + 0x14, 0, 0x1C);
            memset(nested + 0x4C, 0, 0x1C);
            memset(nested + 0x30, 0, 0x1C);
            arena_free_list0_clone(nested);
        }

        memset(record, 0, sizeof(*record));
        arena_free_list0_clone(record);
    }
}
