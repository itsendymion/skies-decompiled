typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;
typedef struct OutputRecord { u8 bytes[0x3C]; } OutputRecord;
typedef struct Output { s32 count; OutputRecord *records; } Output;
extern s32 chunk_edit_find_next_chunk(u8, void *, void **, void **, s32, s32, s32);
extern s32 chunk_edit_find_nth_chunk(u8, void *, void **, u16);
extern void battle_fragments_from_strip_list(void *, OutputRecord *, s32 *, s16, void *);
static inline s16 entry_flags(void *source, u16 ordinal)
{
    void *tag = 0;
    chunk_edit_find_nth_chunk(8, source, &tag, ordinal);
    if (tag == 0) return 0;
    tag = (u8 *)tag + 2;
    return *(s16 *)tag & 0x1FFF;
}
s16 battle_fragments_fill_from_strips(Output *output, void *source, s32 *index)
{
    s16 count;
    s16 i;
    u8 kind;
    void *entry_next;
    void *entry;
    void *cursor;
    void *next;
    s16 flags;
    OutputRecord *record;
    u16 scan_kind;
    kind = 0x40;
    count = 0;
    if (chunk_edit_find_next_chunk(8, source, &cursor, &next, 1, 0, 0)) {
        count = 1;
        cursor = next;
        while (chunk_edit_find_next_chunk(8, source, &cursor, &next, 0, 0, 0)) {
            cursor = next;
            count++;
        }
    }
    if (!count) return 0;
    for (scan_kind = 0x40; scan_kind < 0xFF; scan_kind++) {
        if (chunk_edit_find_next_chunk((u8)scan_kind, source, &entry, &entry_next, 1, 0, 0)) {
            kind = (u8)scan_kind;
            break;
        }
    }
    for (i = 0; i < count; i++) {
        flags = entry_flags(source, (u16)(i + 1));
        record = &output->records[*index];
        if (chunk_edit_find_next_chunk(kind, source, &entry, &entry_next, 0, 0, 0)) {
            battle_fragments_from_strip_list(entry, record, index, flags, source);
            entry = entry_next;
        }
    }
    return count;
}
