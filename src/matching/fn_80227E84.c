typedef unsigned int u32;
typedef signed int s32;

typedef struct Fn80227E84Slot {
    u32 id_00;
} Fn80227E84Slot;

typedef struct Fn80227E84Record {
    u32 field_00;
    u32 field_04;
    u32 field_08;
    Fn80227E84Slot *slot_0C;
    u32 field_10;
    u32 field_14;
} Fn80227E84Record;

extern Fn80227E84Record *texture_cache_records;
extern s32 texture_cache_found_index;

void *texture_cache_find_record(u32 id) {
    s32 i;
    Fn80227E84Record *record;

    if (id + 0x10000U == 0xFFFFU) {
        return 0;
    }

    record = texture_cache_records;
    for (i = 0; i < 0x400; record++, i++) {
        if (record->slot_0C != 0 && record->slot_0C->id_00 == id) {
            texture_cache_found_index = i;
            return record;
        }
    }

    return 0;
}
