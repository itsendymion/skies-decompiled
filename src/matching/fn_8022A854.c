typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct TransferNode {
    u32 valid;
    u32 owner;
    u32 reserved;
    u32 priority;
    void *buffer;
    u32 destination;
    u32 length;
    void (*callback)(void);
} TransferNode;

typedef struct TransferOwner {
    u8 pad_00[0x48];
    void *buffer;
    u8 pad_4C[8];
    u32 length;
} TransferOwner;

extern u32 aram_cache_file_paths[];
extern u8 aram_cache_directory[0x204];
typedef struct TransferRequest {
    u8 bytes[0x24];
} TransferRequest;
extern TransferRequest lbl_803167CC;
extern u32 aram_cache_checksum;
extern volatile s32 aram_transfer_done;
extern s32 aram_cache_fill_index;
extern s32 lbl_80347868;
extern u32 lbl_8034786C;
extern u8 *aram_cache_cursor;
extern TransferNode *aram_cache_fill_entry;
extern TransferOwner *aram_cache_fill_loader;

extern void *memset(void *dest, s32 value, u32 size);
extern void disc_change_to_root(void);
extern s32 stepped_loader_state(TransferOwner *owner);
extern void stepped_loader_set_result(TransferOwner *owner, s32 *value, s32 arg2);
extern void stepped_loader_release_forward(TransferOwner *owner);
extern TransferOwner *stepped_loader_open_forward(u32 value);
extern void disc_error_show_until_recovered(void);
extern s32 disc_error_message_for_status(void);
extern void arena_free_list0_clone(void *value);
extern u32 fn_80241FC8(void);
extern void *fn_802421B8(void);
extern void fn_80243C74(TransferRequest *node, u32 arg1, u32 arg2, s32 queue,
                        void *arg4, u32 arg5, u32 arg6, void (*callback)(void));
extern void fn_80243DD0(u32 value);
extern u32 fn_80243DF0(void);
extern void DCFlushRange(void *address, u32 size);
extern void aram_cache_transfer_callback(void);

static inline u32 TransferChecksum(const u8 *pointer)
{
    u32 sum = 0;
    s32 i;
    for (i = 0; i != 0x204; i++) {
        sum += *pointer++;
    }
    return sum;
}

static inline s32 TransferChecksumValid(const u8 *pointer)
{
    u32 sum;
    s32 valid;
    s32 i;
    valid = 0;
    sum = valid;
    for (i = 0; i != 0x204; i++) {
        sum += *pointer++;
    }
    if (aram_cache_checksum == sum)
        valid = 1;
    return valid;
}

s32 aram_cache_fill_step(s32 *state)
{
    s32 result;
    s32 valid;

    result = 0;
    switch (*state) {
    case 0:
        valid = TransferChecksumValid(aram_cache_directory);
        if (!valid) {
            memset(aram_cache_directory, 0, 0x204);
            aram_cache_checksum = TransferChecksum(aram_cache_directory);
        }
        if (valid == 0) {
            *state = 1;
            aram_cache_fill_index = 0;
            aram_cache_cursor = (u8 *)fn_802421B8() + 0x800000;
            disc_change_to_root();
        } else {
            *state = 5;
        }
        break;
    case 1:
        aram_cache_fill_entry = (TransferNode *)(aram_cache_directory + aram_cache_fill_index * 0x20);
        aram_cache_fill_loader = stepped_loader_open_forward(aram_cache_file_paths[aram_cache_fill_index]);
        lbl_80347868 = 0;
        stepped_loader_set_result(aram_cache_fill_loader, &lbl_80347868, 0);
        *state = 2;
        break;
    case 2:
        if (stepped_loader_state(aram_cache_fill_loader) == 2) {
            *state = 3;
        } else if (disc_error_message_for_status() != -1) {
            disc_error_show_until_recovered();
        }
        break;
    case 3:
        aram_cache_fill_entry->length = aram_cache_fill_loader->length;
        aram_cache_fill_entry->buffer = aram_cache_fill_loader->buffer;
        aram_cache_fill_entry->destination = (u32)aram_cache_cursor;
        aram_cache_cursor += aram_cache_fill_entry->length;
        aram_cache_cursor = (u8 *)(((u32)aram_cache_cursor + 0x1F) & ~0x1F);
        aram_cache_fill_entry->owner = 2;
        aram_cache_fill_entry->priority = 1;
        aram_cache_fill_entry->callback = aram_cache_transfer_callback;
        aram_cache_fill_entry->reserved = 0;
        while (fn_80241FC8() != 0) {
        }
        lbl_8034786C = fn_80243DF0();
        fn_80243DD0(0x20);
        aram_transfer_done = 0;
        DCFlushRange(aram_cache_fill_entry->buffer, aram_cache_fill_entry->length);
        fn_80243C74(&lbl_803167CC, aram_cache_fill_entry->owner, 0, aram_cache_fill_entry->priority,
                    aram_cache_fill_entry->buffer, aram_cache_fill_entry->destination,
                    aram_cache_fill_entry->length, aram_cache_fill_entry->callback);
        while (aram_transfer_done == 0) {
        }
        fn_80243DD0(lbl_8034786C);
        aram_cache_fill_entry->valid = 1;
        arena_free_list0_clone(aram_cache_fill_entry->buffer);
        stepped_loader_release_forward(aram_cache_fill_loader);
        aram_cache_fill_index++;
        if (aram_cache_fill_index >= 0x10) {
            *state = 4;
        } else {
            *state = 1;
        }
        break;
    case 4:
        aram_cache_checksum = TransferChecksum(aram_cache_directory);
        *state = 5;
        break;
    case 5:
        result = 1;
        break;
    }
    return result;
}
