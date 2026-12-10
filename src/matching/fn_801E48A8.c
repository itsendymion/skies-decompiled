typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

/* One 0x20-byte directory record of a packed archive. */
typedef struct ArchiveEntry {
    char name[0x14];
    s32 offset;
    s32 size;
    s32 pad_1C;
} ArchiveEntry;

/* Archive header: entry count at +4, directory records from +8. */
typedef struct Archive {
    s32 pad_00;
    s16 count;
    s16 pad_06;
    ArchiveEntry entries[1];
} Archive;

static inline s32 archive_entry_size(Archive *archive, s32 index)
{
    ArchiveEntry *entry =
        (ArchiveEntry *)((u32)archive->entries + index * sizeof(ArchiveEntry));

    return entry->size;
}

/* Total byte size of the archive: header, directory and every entry's data. */
s32 archive_total_size(Archive *archive)
{
    s32 total = 0;
    s32 i;

    for (i = 0; i < archive->count; i++) {
        total += archive_entry_size(archive, i);
    }
    total += archive->count * 0x20 + 8;
    return total;
}
