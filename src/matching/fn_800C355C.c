typedef signed int s32;
typedef unsigned int u32;

typedef struct Fn800C355CEntry {
    void *result_00;
    u32 field_04;
} Fn800C355CEntry;

typedef struct Fn800C355CList {
    s32 count_00;
    Fn800C355CEntry *entries_04[1];
} Fn800C355CList;

typedef struct Fn800C355CBackref {
    char pad_00[0x14];
    Fn800C355CList *list_14;
} Fn800C355CBackref;

/* Returns the resource of entry `index` in backref->list_14 (or null) and
 * reports the entry's texture table (entry + 8) through `out` when its
 * count word is non-zero. */
void *field_record_model_textures(void **out, Fn800C355CBackref *backref, s32 index) {
    void *result = 0;
    void *entry_out = 0;

    if (index >= 0) {
        Fn800C355CList *list = backref->list_14;

        if (index <= list->count_00 - 1) {
            Fn800C355CEntry *entry = list->entries_04[index];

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
