typedef unsigned int u32;
typedef signed int s32;

typedef struct TextureCacheFindRecordSlot {
    u32 id_00;
} TextureCacheFindRecordSlot;

typedef struct TextureCacheFindRecordRecord {
    u32 field_00;
    u32 field_04;
    u32 field_08;
    TextureCacheFindRecordSlot *slot_0C;
    u32 field_10;
    u32 field_14;
} TextureCacheFindRecordRecord;

extern TextureCacheFindRecordRecord *texture_cache_records;
extern s32 texture_cache_found_index;

void *texture_cache_find_record(u32 id) {
    s32 i;
    TextureCacheFindRecordRecord *record;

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
