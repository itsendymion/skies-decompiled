typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct TextAllocateRecordBuffer {
    char pad_00[0x30];
    u16 count_30;
    u16 codes_32[1];
} TextAllocateRecordBuffer;

extern void *text_heap;

extern TextAllocateRecordBuffer *heap_allocate_zeroed(void *heap, s32 size);

static inline u32 fn_801E2800_next(u8 **cursor)
{
    u32 result;
    u8 lead;
    s8 trail;

    lead = **cursor;
    result = lead;
    if (lead < 0x80) {
        (*cursor)++;
    } else if (lead >= 0x81 && lead <= 0x98) {
        (*cursor)++;
        trail = **cursor;
        result = (u32)(((u16)lead << 8) | (u8)trail);
        (*cursor)++;
    } else {
        result = 0x8197;
    }
    return result;
}

TextAllocateRecordBuffer *text_allocate_record(u8 *text, s16 limit)
{
    s32 count = 0;
    u8 *cursor = text;
    u32 code;
    TextAllocateRecordBuffer *buffer;
    u16 *output;
    s32 i;

    while (((code = fn_801E2800_next(&cursor)) & 0xFFFF) != 0) {
        if ((u16)code != 0xA) {
            limit--;
            if (limit <= 0) {
                break;
            }
        }
        count++;
    }
    if (count == 0) {
        return 0;
    }
    buffer = heap_allocate_zeroed(text_heap, ((count + 1) / 2) * 4 + 0x34);
    if (buffer == 0) {
        return 0;
    }
    cursor = text;
    buffer->count_30 = count;
    output = buffer->codes_32;
    for (i = 0; i < count; i++) {
        *output++ = (u16)fn_801E2800_next(&cursor);
    }
    return buffer;
}
