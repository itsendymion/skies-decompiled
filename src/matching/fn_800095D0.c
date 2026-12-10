typedef signed short s16;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Fn800095D0Entry {
    u32 field_00;
    u32 field_04;
    u32 field_08;
    u32 field_0C;
} Fn800095D0Entry;

extern void battle_resource_release_payloads(Fn800095D0Entry* entries);
extern int battle_entry_status_or_create(Fn800095D0Entry* entry);
extern s16 records16_count_through_sentinel(Fn800095D0Entry* entries);
extern void arena_free_list0_clone(void* ptr);
extern Fn800095D0Entry* arena_allocate_tracked(int size);
extern void* memcpy(void* dest, const void* src, unsigned long count);

/* Replaces a table with an unpacked copy of `entries`: it copies each
   16-byte record, allocates its payload and copies the payload bytes from
   the packed source, then frees the source buffer. */
Fn800095D0Entry* battle_resource_unpack_table(Fn800095D0Entry* old_entries, Fn800095D0Entry* entries, void* owner) {
    Fn800095D0Entry* src;
    Fn800095D0Entry* dst;
    Fn800095D0Entry* out;
    s16 count;
    s16 index;

    if (old_entries != 0) {
        battle_resource_release_payloads(old_entries);
        arena_free_list0_clone(old_entries);
    }

    count = records16_count_through_sentinel(entries);
    out = arena_allocate_tracked(count * 0x10);

    dst = out;
    src = entries;
    index = 0;
    while (index < count) {
        *dst = *src;

        if (battle_entry_status_or_create(dst) != 0) {
            /* The source +0xC is a file-relative offset; the destination +0xC is the new payload. */
            memcpy((void*)dst->field_0C, (u8*)entries + src->field_0C, dst->field_08);
        }

        src++;
        dst++;
        index++;
    }

    if (owner != 0) {
        arena_free_list0_clone(owner);
    } else {
        arena_free_list0_clone(entries);
    }

    return out;
}
