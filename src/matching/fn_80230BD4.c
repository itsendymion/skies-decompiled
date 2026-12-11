typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;

typedef struct ChunkEditFindNthChunkRecords {
    u16 *primary_00;
    u16 *secondary_04;
} ChunkEditFindNthChunkRecords;

typedef struct ChunkEditFindNthChunkInput {
    u8 pad_00[4];
    ChunkEditFindNthChunkRecords *records_04;
} ChunkEditFindNthChunkInput;

s32 chunk_edit_find_nth_chunk(u8 kind, ChunkEditFindNthChunkInput *input, u16 **out, u16 remaining) {
    u8 c;
    ChunkEditFindNthChunkRecords *records;
    u16 *record;
    u16 code;
    u16 count;
    s32 swapped;
    u8 step;

    records = input->records_04;
    step = 1;
    if (records == 0) {
        *out = 0;
        return 0;
    }
    if (kind >= 0x20 && kind < 0x38) {
        record = records->primary_00;
        step = 2;
        swapped = 1;
    } else {
        record = records->secondary_04;
        swapped = 0;
    }
    if (record == 0) {
        return 0;
    }
    if (swapped) {
        code = record[1];
    } else {
        code = record[0];
    }
    while ((code & 0xFF) != 0xFF) {
        if (swapped) {
            count = record[0];
            code = record[1];
            record += 2;
        } else {
            code = record[0];
            count = record[1];
            record += 2;
        }
        c = code;
        if (c == kind) {
            remaining--;
            if (remaining == 0) {
                *out = record - 2;
                return 1;
            }
        }
        if (step > 1) {
            return 0;
        }
        if ((u8)c < 1) {
            record -= 1;
        } else if ((u8)c < 8) {
            record -= 1;
        } else if ((u8)c >= 0x10) {
            count *= step;
            while (count != 0) {
                record += 1;
                count--;
            }
        }
    }
    *out = 0;
    return 0;
}
