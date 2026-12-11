typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;

typedef struct {
    u32 count;
    u8* entries;
} FieldRecordFindKeyTable;

#pragma scheduling off

/* Linear search of the 0x68-byte map entries for the id word at +0x04 equal
   to (u16)key; returns the entry or null. */
void* field_record_find_key(FieldRecordFindKeyTable* table, u32 key) {
    s32 count = table->count;
    u32 target = (u16)key;
    u8* entry = table->entries;

    while (count > 0) {
        if (target == *(u32*)(entry + 4)) {
            return entry;
        }

        entry += 0x68;
        count--;
    }

    return 0;
}
