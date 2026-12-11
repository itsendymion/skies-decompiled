typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct TextAllocateRecordForStringBuffer {
    char pad_00[0x30];
    u16 count_30;
    u16 codes_32[1];
} TextAllocateRecordForStringBuffer;

extern void *text_heap;

extern s32 strlen(const u8 *text);
extern TextAllocateRecordForStringBuffer *heap_allocate_zeroed(void *heap, s32 size);

static inline u32 fn_801E2944_next(u8 **cursor)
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

static inline s32 fn_801E2944_count(u8 *text, s32 length)
{
    s32 count;
    s32 i;
    u8 *cursor;

    count = 0;
    cursor = text;
    for (i = 0; i < length; i++) {
        if (*cursor >= 0x80) {
            i++;
            cursor++;
        }
        count++;
        cursor++;
    }
    return count;
}

static inline void fn_801E2944_decode(TextAllocateRecordForStringBuffer *buffer, u8 *text, s32 count)
{
    u8 *cursor;
    u16 *code;
    s32 i;

    cursor = text;
    buffer->count_30 = count;
    code = buffer->codes_32;
    for (i = 0; i < count; i++) {
        *code++ = fn_801E2944_next(&cursor);
    }
}

TextAllocateRecordForStringBuffer *text_allocate_record_for_string(u8 *text)
{
    s32 length;
    s32 count;
    TextAllocateRecordForStringBuffer *buffer;

    if (text == 0) {
        return 0;
    }
    length = strlen(text);
    count = fn_801E2944_count(text, length);
    if (count == 0) {
        return 0;
    }
    buffer = heap_allocate_zeroed(text_heap, ((count + 1) / 2) * 4 + 0x34);
    if (buffer == 0) {
        return 0;
    }
    fn_801E2944_decode(buffer, text, count);
    return buffer;
}
