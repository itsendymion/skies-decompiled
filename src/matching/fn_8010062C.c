typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

typedef struct {
    u32 count;
    u8* entries;
} FieldRecordFindIdTable;

#pragma scheduling off

/* Finds the map entry whose +0x00 id equals (u16)key: tries entries[key]
   first, then a linear search. Only runs when key < count. */
void* field_record_find_id(FieldRecordFindIdTable* table, u32 key) {
    s32 count = table->count;
    u32 target = (unsigned short)key;

    if (count > target) {
        u32 offset = target * 0x68;
        u8* entry = table->entries;

        if (*(u32*)(entry + offset) != target) {
            while (count > 0) {
                if (target == *(u32*)entry) {
                    return entry;
                }

                entry += 0x68;
                count--;
            }

        } else {
            return entry + offset;
        }
    }

    return 0;
}
