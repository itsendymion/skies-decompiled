typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct AramCacheReadBackEntry {
    s32 valid_00;
    u32 owner_04;
    u8 pad_08[4];
    u32 priority_0C;
    u8 pad_10[4];
    u32 source_14;
    u32 length_18;
    void (*callback_1C)(void);
} AramCacheReadBackEntry;

typedef struct AramCacheReadBackRequest {
    u8 pad_00[0x24];
} AramCacheReadBackRequest;

extern u8 aram_cache_directory[0x204];
extern u32 aram_cache_checksum;
extern AramCacheReadBackRequest lbl_803167CC;
extern volatile s32 aram_transfer_done;

extern void *arena_allocate_tracked(u32 size);
extern u32 fn_80241FC8(void);
extern u32 fn_80243DF0(void);
extern void fn_80243DD0(u32 size);
extern void DCInvalidateRange(void *address, u32 length);
extern void fn_80243C74(AramCacheReadBackRequest *request, u32 owner, u32 type, u32 priority, u32 source,
                        u32 destination, u32 length, void (*callback)(void));

static inline s32 fn_8022ACA8_present(s32 index)
{
    u32 sum;
    s32 present;
    s32 valid;
    s32 i;

    present = 0;
    valid = present;
    sum = present;
    for (i = 0; i != 0x204; i++) {
        sum += aram_cache_directory[i];
    }
    if (aram_cache_checksum == sum) {
        valid = 1;
    }
    if (valid) {
        present = ((AramCacheReadBackEntry *)aram_cache_directory)[index].valid_00;
    }
    return present;
}

void *aram_cache_read_back(s32 index)
{
    AramCacheReadBackEntry *entry;
    void *buffer = 0;
    u32 chunk;

    if (fn_8022ACA8_present(index)) {
        entry = &((AramCacheReadBackEntry *)aram_cache_directory)[index];
        if (entry->valid_00 != 0) {
            buffer = arena_allocate_tracked(entry->length_18);
            if (buffer != 0) {
                while (fn_80241FC8() != 0) {
                }
                chunk = fn_80243DF0();
                fn_80243DD0(0x20);
                aram_transfer_done = 0;
                DCInvalidateRange(buffer, entry->length_18);
                fn_80243C74(&lbl_803167CC, entry->owner_04, 1, entry->priority_0C, entry->source_14,
                            (u32)buffer, entry->length_18, entry->callback_1C);
                while (aram_transfer_done == 0) {
                }
                fn_80243DD0(chunk);
            }
        }
    }
    return buffer;
}
