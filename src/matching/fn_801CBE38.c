typedef signed int s32;
typedef unsigned char u8;

typedef struct FileRequestPumpQueueEntry {
    u8 pad_00[0x54];
    s32 size_54;
    u8 pad_58[0x30];
    s32 priority_88;
    s32 base_priority_8C;
} FileRequestPumpQueueEntry;

typedef struct FileRequestPumpQueueOwner {
    void *handle_00;
    void *buffer_04;
} FileRequestPumpQueueOwner;

typedef struct FileRequestPumpQueueResult {
    void *handle_00;
    void *buffer_04;
    s32 size_08;
} FileRequestPumpQueueResult;

typedef struct FileRequestPumpQueueRequest {
    u8 pad_00[4];
    FileRequestPumpQueueEntry *entry_04;
    void *buffer_08;
    void *owned_0C;
    s32 result_10;
    u8 pad_14[4];
    void *data_18;
    s32 size_1C;
    s32 cancelled_20;
    FileRequestPumpQueueOwner *owner_24;
    void (*callback_28)(void *, FileRequestPumpQueueResult *);
    void *context_2C;
    struct FileRequestPumpQueueRequest *next_30;
} FileRequestPumpQueueRequest;

extern FileRequestPumpQueueRequest *file_request_queue;

extern FileRequestPumpQueueEntry *loader_open_stepped(void *handle);
extern s32 file_request_step(FileRequestPumpQueueRequest *request);
extern void loader_release(FileRequestPumpQueueEntry *entry);
extern void arena_free_list2(void *block);

s32 file_request_pump_queue(void) {
    FileRequestPumpQueueRequest **link;
    FileRequestPumpQueueRequest *node;
    FileRequestPumpQueueRequest **cursor;
    FileRequestPumpQueueRequest *request;
    FileRequestPumpQueueEntry *entry;
    s32 status;
    s32 priority;
    s32 other;
    void *value;
    FileRequestPumpQueueResult result;

    while (file_request_queue != 0) {
        link = 0;
        if (file_request_queue != 0) {
            link = &file_request_queue;
            for (cursor = &file_request_queue->next_30; (node = *cursor) != 0; cursor = &node->next_30) {
                if ((*link)->entry_04 != 0) {
                    priority = (*link)->entry_04->priority_88;
                } else {
                    priority = 1;
                }
                if (node->entry_04 != 0) {
                    other = node->entry_04->priority_88;
                } else {
                    other = 1;
                }
                if (priority < other) {
                    link = cursor;
                }
            }
        }
        request = *link;
        if (request->owner_24 != 0 && request->entry_04 == 0 && request->result_10 != -1) {
            request->buffer_08 = 0;
            (*link)->entry_04 = loader_open_stepped((*link)->owner_24->handle_00);
            (*link)->entry_04->base_priority_8C = 1;
            (*link)->entry_04->priority_88 = 1;
        }
        status = file_request_step(*link);
        if (status == 1) {
            request = *link;
            value = (void *)request->entry_04->size_54;
            request->result_10 = (s32)value;
            (*link)->size_1C = (s32)value;
            value = (*link)->buffer_08;
            (*link)->owner_24->buffer_04 = value;
            (*link)->data_18 = value;
            return 4;
        }
        entry = (*link)->entry_04;
        if (entry != 0) {
            entry->priority_88 = entry->base_priority_8C;
        }
        request = *link;
        if (request->callback_28 != 0 && request->cancelled_20 == 0 && status != -1) {
            if (request->owner_24 != 0) {
                result.handle_00 = request->owner_24->handle_00;
            } else {
                result.handle_00 = 0;
            }
            request = *link;
            result.buffer_04 = request->data_18;
            result.size_08 = request->size_1C;
            request->callback_28(request->context_2C, &result);
            value = result.buffer_04;
            (*link)->data_18 = value;
            (*link)->owner_24->buffer_04 = value;
            (*link)->size_1C = result.size_08;
        }
        if ((*link)->owner_24 != 0) {
            (*link)->owner_24->handle_00 = 0;
            entry = (*link)->entry_04;
            if (entry != (FileRequestPumpQueueEntry *)(*link)->owner_24 && entry != 0) {
                loader_release(entry);
                (*link)->entry_04 = 0;
            }
        }
        if ((*link)->owned_0C != 0) {
            arena_free_list2((*link)->buffer_08);
        }
        request = *link;
        arena_free_list2(request);
        *link = request->next_30;
    }
    return 3;
}
