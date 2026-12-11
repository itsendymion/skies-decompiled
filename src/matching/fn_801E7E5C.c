typedef signed short s16;
typedef signed int s32;

typedef struct TexcoordScrollVTreeEntry {
    s32 count;
    s16 *data;
    s16 *offsets;
} TexcoordScrollVTreeEntry;

typedef struct TexcoordScrollVTreeObject {
    s32 count;
    TexcoordScrollVTreeEntry *entries;
} TexcoordScrollVTreeObject;

extern s32 ninja_chunk_length_words(s32 code);

static inline s16 ShiftOffsets(TexcoordScrollVTreeObject *object, s16 delta) {
    s16 last;
    TexcoordScrollVTreeEntry *entry;
    s32 remaining;
    s32 outer_count;
    s16 *data;
    s16 *offsets;
    s16 *record;
    s32 record_count;
    s32 block_count;
    s32 step;

    last = 0;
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
                record += step * record_count;
                remaining -= record_count * 2;
                do {
                    offsets[1] += delta;
                    if (offsets[1] <= -0x4000 || offsets[1] >= 0x800) {
                        last = offsets[1];
                    }
                    record_count--;
                    offsets += 2;
                } while (record_count > 0);
                block_count--;
            } while (block_count > 0);
        } while (remaining > 0);
        entry++;
        outer_count--;
    } while (outer_count > 0);
    return last;
}

static inline void WrapOffsets(TexcoordScrollVTreeObject *object, s16 last) {
    s16 *data;
    s32 remaining;
    s16 wrap;
    s16 *record;
    s32 record_count;
    s16 *offsets;
    TexcoordScrollVTreeEntry *entry;
    s32 block_count;
    s32 outer_count;
    s32 step;

    outer_count = object->count;
    entry = object->entries;
    wrap = last < 0x4000 ? 0x4000 : -0x4000;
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
                record += step * record_count;
                remaining -= record_count * 2;
                do {
                    offsets[1] += wrap;
                    record_count--;
                    offsets += 2;
                } while (record_count > 0);
                block_count--;
            } while (block_count > 0);
        } while (remaining > 0);
        entry++;
        outer_count--;
    } while (outer_count > 0);
}

/* Second-coordinate twin of texcoord_scroll_u_tree: scrolls and re-wraps offsets[1] of every pair. */
void texcoord_scroll_v_tree(TexcoordScrollVTreeObject *object, s16 delta) {
    s16 last;
    last = ShiftOffsets(object, delta);

    if (last != 0) {
        WrapOffsets(object, last);
    }
}
