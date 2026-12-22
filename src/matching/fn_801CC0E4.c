typedef int s32;

typedef struct FileRequestCancelOwnerOwner {
    char pad_00[0x4];
    void *field_04;
} FileRequestCancelOwnerOwner;

typedef struct FileRequestCancelOwnerNode {
    char pad_00[0x4];
    void *field_04;
    char pad_08[0x8];
    s32 field_10;
    char pad_14[0xC];
    s32 field_20;
    FileRequestCancelOwnerOwner *owner_24;
    char pad_28[0x8];
    struct FileRequestCancelOwnerNode *next_30;
} FileRequestCancelOwnerNode;

extern const char file_request_null_message[];
extern FileRequestCancelOwnerNode *file_request_queue;
__declspec(section ".sdata2") extern const char file_request_source_name[];

extern void loader_cancel(void *arg0);
extern void file_request_pump_queue(void);
extern void boot_report_fatal_error(const char *file, int line, const char *message, ...);
extern void arena_free_list2(FileRequestCancelOwnerOwner *arg0);
extern void arena_free_list0_clone(void *arg0);

/*
 * Cancels and releases a file-request owner ("fpauto") created by
 * file_request_queue_read/fn_801CC2A0: marks its queued requests cancelled, pumps the
 * queue once, then frees its data buffer and the owner itself.
 */
#pragma optimize_for_size on
void file_request_cancel_owner(FileRequestCancelOwnerOwner *arg0) {
    FileRequestCancelOwnerNode *node;

    if (arg0 == 0) {
        boot_report_fatal_error(file_request_source_name, 0x2C7, file_request_null_message);
    }

    node = file_request_queue;
    if (node != 0) {
        if (node->owner_24 == arg0 && node->field_04 != 0) {
            loader_cancel(node->field_04);
        }

        node = file_request_queue;
        while (node != 0) {
            if (node->owner_24 == arg0) {
                /* +0x10 result, +0x20 cancel flag. */
                node->field_10 = -1;
                node->field_20 = 1;
            }
            node = node->next_30;
        }

        file_request_pump_queue();
    }

    if (arg0->field_04 != 0) {
        arena_free_list0_clone(arg0->field_04);
        arg0->field_04 = 0;
    }

    arena_free_list2(arg0);
}
#pragma optimize_for_size reset
