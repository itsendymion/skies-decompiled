typedef signed short s16;
typedef signed int s32;

typedef struct TexcoordTableApplyEntry {
    s32 count;
    s16 *data;
    s16 *offsets;
} TexcoordTableApplyEntry;

typedef struct TexcoordTableApplyObject {
    s32 count;
    TexcoordTableApplyEntry *entries;
} TexcoordTableApplyObject;

extern s32 ninja_chunk_length_words(s32 code);
extern void fn_80232E94(void *address, s32 size);
extern void fn_80231A18(void);

void texcoord_table_apply(TexcoordTableApplyObject *object, s16 x, s16 y) {
    s32 block_count;
    s32 record_count;
    s32 step;
    s16 *record;
    s16 *offsets;
    s16 *data;
    s32 outer_count;
    s32 remaining;
    TexcoordTableApplyEntry *entry;

    outer_count = object->count;
    entry = object->entries;
    do {
        remaining = entry->count - 1;
        data = entry->data;
        offsets = entry->offsets;
        do {
            record = data + *offsets;
            remaining--;
            offsets++;
            step = ninja_chunk_length_words(record[0] & 0xFF);
            block_count = record[2] & ~0xC000;
            record += 3;
            do {
                record_count = *record++;
                if ((s16)record_count < 0) {
                    record_count = -record_count;
                }
                remaining -= record_count * 2;
                do {
                    record[1] = *offsets + x;
                    record_count--;
                    offsets++;
                    record[2] = *offsets + y;
                    offsets++;
                    record += step;
                } while (record_count > 0);
                block_count--;
            } while (block_count > 0);
        } while (remaining > 0);
        entry++;
        fn_80232E94(data, (char *)record - (char *)data);
        outer_count--;
    } while (outer_count > 0);
    fn_80231A18();
}
