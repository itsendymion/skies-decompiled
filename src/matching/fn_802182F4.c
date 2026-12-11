typedef signed char s8;
typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;

typedef struct VaList {
    char gpr;
    char fpr;
    char reserved[2];
    char *input_arg_area;
    char *reg_save_area;
} VaList[1];

#define va_start(arguments, last) ((void)last, __builtin_va_info(&arguments))
#define VA_INT(arguments) (*(int *)__va_arg((arguments), 1))

typedef struct MusicQueueRequestListRequest {
    s32 field_00;
    s32 count_04;
    u8 pairs_08[16][2];
} MusicQueueRequestListRequest;

extern MusicQueueRequestListRequest music_request_pending;
extern MusicQueueRequestListRequest music_request_current;
extern u32 music_sequence_handle;

void *memset(void *destination, s32 value, u32 length);
extern void *__va_arg(struct VaList *arguments, int type);
extern s32 words_blocks_equal(const void *left, const void *right, s32 count);
extern void words_copy_block(void *destination, const void *source, s32 size);
extern void fn_8026DBD4(u32 handle);
extern void fn_8026DCE4(s32 arg0, s32 arg1, u32 handle, s32 arg3);

static inline s32 submit_request(MusicQueueRequestListRequest *request)
{
    u32 handle;

    handle = music_sequence_handle;
    if (handle != -1) {
        if (request->count_04 > 1) {
            fn_8026DBD4(handle);
            music_sequence_handle = -1;
        } else {
            fn_8026DCE4(0, 500, handle, 1);
        }
        music_request_current.count_04 = 0;
    }
    words_copy_block(&music_request_pending, request, 0x28);
    return 1;
}

s32 music_queue_request_list(s32 owner, s32 count, s8 kind, s8 mode, ...)
{
    MusicQueueRequestListRequest request;
    MusicQueueRequestListRequest single;
    VaList arguments;
    s32 i;

    if (count == 1) {
        memset(&single, 0, 0x28);
        single.count_04 = 1;
        single.field_00 = 0;
        single.pairs_08[0][0] = kind;
        single.pairs_08[0][1] = mode;
        if (single.count_04 == music_request_current.count_04 &&
            words_blocks_equal(single.pairs_08, music_request_current.pairs_08, single.count_04 * 2) != 0) {
            music_request_pending.count_04 = 0;
            return 1;
        }
        return submit_request(&single);
    }
    memset(&request, 0, 0x28);
    request.count_04 = count;
    request.field_00 = kind < 0;
    request.pairs_08[0][0] = kind;
    request.pairs_08[0][1] = mode;
    va_start(arguments, mode);
    for (i = 1; i < count; i++) {
        request.pairs_08[i][0] = VA_INT(arguments);
        request.pairs_08[i][1] = VA_INT(arguments);
    }
    if (request.count_04 == music_request_current.count_04 &&
        words_blocks_equal(request.pairs_08, music_request_current.pairs_08, request.count_04 * 2) != 0) {
        music_request_pending.count_04 = 0;
        return 1;
    }
    return submit_request(&request);
}
