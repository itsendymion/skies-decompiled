typedef signed int s32;
typedef unsigned int u32;

typedef struct FieldRecordModelTexturesEntry {
    void *result_00;
    u32 field_04;
} FieldRecordModelTexturesEntry;

typedef struct FieldRecordModelTexturesList {
    s32 count_00;
    FieldRecordModelTexturesEntry *entries_04[1];
} FieldRecordModelTexturesList;

typedef struct FieldRecordModelTexturesBackref {
    char pad_00[0x14];
    FieldRecordModelTexturesList *list_14;
} FieldRecordModelTexturesBackref;

/* Returns the resource of entry `index` in backref->list_14 (or null) and
 * reports the entry's texture table (entry + 8) through `out` when its
 * count word is non-zero. */
void *field_record_model_textures(void **out, FieldRecordModelTexturesBackref *backref, s32 index) {
    void *result = 0;
    void *entry_out = 0;

    if (index >= 0) {
        FieldRecordModelTexturesList *list = backref->list_14;

        if (index <= list->count_00 - 1) {
            FieldRecordModelTexturesEntry *entry = list->entries_04[index];

            if (entry != 0) {
                result = entry->result_00;
                if ((entry_out = (char *)entry + 0x8) != 0) {
                    /* texture table count_04 == 0 */
                    if (*(void **)((char *)entry_out + 0x4) == 0) {
                        entry_out = 0;
                    }
                }
            }
        }
    }

    if (out != 0) {
        *out = entry_out;
    }
    return result;
}
