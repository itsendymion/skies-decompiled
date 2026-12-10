typedef struct ResourceEntry {
    unsigned char pad_0[0x28];
    void *first;
    void *second;
} ResourceEntry;

typedef struct ResourceOwner {
    unsigned char pad_0[0x24];
    unsigned char *table;
} ResourceOwner;

extern void panel_record_finish_animation(void *resource);

void shop_release_child_visuals(ResourceOwner *owner) {
    int offset;
    int index;

    for (index = 0, offset = 0; index < 19; index++, offset += 4) {
        ResourceEntry *entry =
            *(ResourceEntry **)(owner->table + 0x1F8 + offset);

        if (entry != 0) {
            if (entry->first != 0) {
                panel_record_finish_animation(entry->first);
            }

            entry = *(ResourceEntry **)(owner->table + 0x1F8 + offset);
            if (entry->second != 0) {
                panel_record_finish_animation(entry->second);
            }
        }
    }
}
