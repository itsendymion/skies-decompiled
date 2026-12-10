typedef unsigned char u8;
typedef unsigned int u32;

typedef struct RelocEntry801E33C8 {
    void *target;
    u32 count;
} RelocEntry801E33C8;

typedef struct RelocHeader801E33C8 {
    u8 magic[4];
    u32 pad04;
    RelocEntry801E33C8 *entries;
    u32 entry_count;
} RelocHeader801E33C8;

extern u32 lbl_8034BF80;

/*
 * Relocates a loaded "AFNT" font image in place: turns the entry-table,
 * entry-target and child +0x04 offsets into absolute pointers. Not idempotent.
 */
void font_relocate(RelocHeader801E33C8 *header) {
    u32 magic;
    int matched;
    u8 *magic_bytes;

    /* lbl_8034BF80 holds the bytes "AFNT". */
    magic = lbl_8034BF80;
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
        RelocEntry801E33C8 *entry;

        header->entries = (RelocEntry801E33C8 *)((u8 *)header->entries + (u32)header);
        entry = header->entries;

        for (i = 0; i < header->entry_count; entry++, i++) {
            RelocEntry801E33C8 *child;

            entry->target = (void *)((u8 *)entry->target + (u32)header);
            child = entry->target;

            for (j = 0; j < entry->count; j++, child++) {
                /* The child's second word is an offset despite the reused field name. */
                child->count = (u32)((u8 *)child->count + (u32)header);
            }
        }
    }
}
