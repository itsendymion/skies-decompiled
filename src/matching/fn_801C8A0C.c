typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct ModelChunkFindNameEntry {
    s8 first_00;
    char pad_01[0x0F];
    s16 length_10;
    s16 suffixes_12;
    s8 suffix_14[0x04];
    s32 value_18;
} ModelChunkFindNameEntry;

extern ModelChunkFindNameEntry collision_volume_names[];

extern s32 fn_8025EF48(const s8 *left, const s8 *right, u32 count);
extern s32 fn_8025EF88(const s8 *left, const s8 *right);

s32 model_chunk_find_name(s8 *name)
{
    ModelChunkFindNameEntry *entry = collision_volume_names;
    s8 *cursor = name;
    s32 remaining = 0x37;
    s32 length;
    s8 c;

    do {
        if (entry->first_00 == *cursor) {
            length = entry->length_10;
            if (length > 0 && fn_8025EF48(cursor, (s8 *)entry, length) == 0) {
                c = cursor[length];
                if (c == 0) {
                    if (entry->suffixes_12 == 0) {
                        return entry->value_18;
                    }
                }
                if (c != 0) {
                    if (entry->suffixes_12 > 0) {
                        cursor += length;
                        do {
                            if (fn_8025EF88(cursor, entry->suffix_14) == 0) {
                                return entry->value_18;
                            }
                            remaining--;
                            entry++;
                        } while (entry->length_10 == 0 && remaining > 0);
                        cursor = name;
                        remaining++;
                        entry--;
                    }
                }
            }
        } else if (entry->first_00 > *cursor) {
            break;
        }
        remaining--;
        entry++;
    } while (remaining > 0);
    return -1;
}
