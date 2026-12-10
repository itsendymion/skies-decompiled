typedef signed short s16;
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Entry {
    s16 key;
    s16 kind;
    u32 field_04;
    int size;
    union {
        void* pointer;
        u32 offset;
    } payload;
} Entry;

extern void* memcpy(void*, const void*, unsigned long);
extern void* arena_allocate_tracked(int);
extern void arena_free_list0_clone(void*);
extern int battle_command_allocate_payload(Entry*);
extern int battle_command_allocate_payload_second(Entry*);

Entry* battle_resource_unpack_file(Entry* input)
{
    Entry header;
    s16 index;
    Entry* out;
    s16 count;
    Entry* dst;
    Entry* src;
    Entry* original;
    int copied;

    original = input;
    memcpy(&header, input, 0x10);
    input++;
    src = input;

    {
        s16 scanned = 0;
        Entry* entry = input;

        for (;;) {
            if (entry->key < 0) {
                count = scanned + 1;
                break;
            }
            entry++;
            scanned++;
        }
    }

    out = arena_allocate_tracked((count + 1) * 0x10);
    dst = out;
    for (index = 0; index < count; index++) {
        dst[1] = *src;
        copied = battle_command_allocate_payload(&out[index + 1]);
        if (copied == 0) {
            copied = battle_command_allocate_payload_second(&out[index + 1]);
        }
        if (copied != 0) {
            memcpy(dst[1].payload.pointer, (u8*)input + src->payload.offset, dst[1].size);
        }
        src++;
        dst++;
    }

    arena_free_list0_clone(original);
    return out;
}
