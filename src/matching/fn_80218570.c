typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;

typedef struct MusicQueueRequestRequest {
    s32 field_00;
    s32 count_04;
    u8 kind_08;
    u8 mode_09;
    u8 pad_0a[0x1e];
} MusicQueueRequestRequest;

extern MusicQueueRequestRequest music_request_pending;
extern MusicQueueRequestRequest music_request_current;
extern u32 music_sequence_handle;

void *memset(void *destination, s32 value, u32 length);
extern s32 words_blocks_equal(const void *left, const void *right, s32 count);
extern void words_copy_block(void *destination, const void *source, s32 size);
extern void fn_8026DBD4(u32 handle);
extern void fn_8026DCE4(s32 arg0, s32 arg1, u32 handle, s32 arg3);

s32 music_queue_request(s32 owner, u8 kind, u8 mode) {
    MusicQueueRequestRequest request;
    u32 handle;

    memset(&request, 0, 0x28);
    request.count_04 = 1;
    request.field_00 = 0;
    request.kind_08 = kind;
    request.mode_09 = mode;
    if (request.count_04 == music_request_current.count_04 &&
        words_blocks_equal(&request.kind_08, &music_request_current.kind_08, request.count_04 * 2) != 0) {
        music_request_pending.count_04 = 0;
        return 1;
    }
    handle = music_sequence_handle;
    if (handle != -1) {
        if (request.count_04 > 1) {
            fn_8026DBD4(handle);
            music_sequence_handle = -1;
        } else {
            fn_8026DCE4(0, 500, handle, 1);
        }
        music_request_current.count_04 = 0;
    }
    words_copy_block(&music_request_pending, &request, 0x28);
    return 1;
}
