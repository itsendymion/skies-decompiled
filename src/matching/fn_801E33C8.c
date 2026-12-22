typedef unsigned char u8;
typedef unsigned int u32;

typedef struct FontRelocateRelocEntry {
    void *target;
    u32 count;
} FontRelocateRelocEntry;

typedef struct FontRelocateRelocHeader {
    u8 magic[4];
    u32 pad04;
    FontRelocateRelocEntry *entries;
    u32 entry_count;
} FontRelocateRelocHeader;

extern u32 font_file_magic;

/*
 * Relocates a loaded "AFNT" font image in place: turns the entry-table,
 * entry-target and child +0x04 offsets into absolute pointers. Not idempotent.
 */
void font_relocate(FontRelocateRelocHeader *header) {
    u32 magic;
    int matched;
    u8 *magic_bytes;

    /* font_file_magic holds the bytes "AFNT". */
    magic = font_file_magic;
    magic_bytes = (u8 *)&magic;
    if (header->magic[0] != magic_bytes[0]) {
        matched = 0;
    } else if (header->magic[1] != magic_bytes[1]) {
        matched = 0;
    } else if (header->magic[2] != magic_bytes[2]) {
        matched = 0;
    } else if (header->magic[3] != magic_bytes[3]) {
        matched = 0;
    } else {
        matched = 1;
    }

    if (matched != 0) {
        u32 i;
        u32 j;
        FontRelocateRelocEntry *entry;

        header->entries = (FontRelocateRelocEntry *)((u8 *)header->entries + (u32)header);
        entry = header->entries;

        for (i = 0; i < header->entry_count; entry++, i++) {
            FontRelocateRelocEntry *child;

            entry->target = (void *)((u8 *)entry->target + (u32)header);
            child = entry->target;

            for (j = 0; j < entry->count; j++, child++) {
                /* The child's second word is an offset despite the reused field name. */
                child->count = (u32)((u8 *)child->count + (u32)header);
            }
        }
    }
}
