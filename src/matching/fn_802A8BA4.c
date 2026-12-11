typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct DisplayListCloseRecordingBuffer {
    u8 *base_00;
    u32 offset_04;
} DisplayListCloseRecordingBuffer;

typedef struct DisplayListCloseRecordingHeader {
    u8 pad_00[8];
    u32 offset_08;
    u32 offset_0C;
} DisplayListCloseRecordingHeader;

typedef struct CacheState {
    unsigned char pad_00[0x48];
    s32 field_48;
    s32 field_4C;
} CacheState;

extern s32 draw_pass;
extern s32 loaded_projection;
extern s32 loaded_position_matrix;
extern u8 *display_list_memory;
extern u8 *display_list_open_block;
extern DisplayListCloseRecordingBuffer *display_list_open_span;
extern DisplayListCloseRecordingHeader *display_list_header;
extern s32 display_list_drawn;
extern CacheState render_state_current;

extern u32 fn_80251E48(void);
extern void DCFlushRange(void *start, u32 length);

s32 display_list_close_recording(void)
{
    u32 count;
    u8 *cursor;
    u32 n;
    u8 *end;

    if (display_list_memory == 0) {
        draw_pass = 1;
        return 0;
    }
    display_list_open_span->offset_04 = fn_80251E48();
    if (display_list_drawn == 0) {
        draw_pass = 1;
        return 0;
    }
    switch (draw_pass) {
    case 1:
    case 2:
        display_list_header->offset_08 = display_list_open_block - display_list_memory;
        break;
    case 3:
    case 4:
    case 5:
    case 6:
        display_list_header->offset_0C = display_list_open_block - display_list_memory;
        break;
    }

    count = 0x40 - (display_list_open_span->offset_04 & 0x3F);
    cursor = display_list_open_span->base_00 + display_list_open_span->offset_04;
    for (n = 0; n < count; n++) {
        *cursor++ = 0;
    }
    DCFlushRange(display_list_open_span->base_00, display_list_open_span->offset_04 + count);
    end = display_list_open_span->base_00 + display_list_open_span->offset_04 + count;
    draw_pass = 1;
    loaded_projection = 2;
    loaded_position_matrix = 5;
    render_state_current.field_4C = render_state_current.field_48 = -1;
    return end - display_list_memory;
}
