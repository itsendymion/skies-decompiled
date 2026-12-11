typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct DisplayListOpenRecordingHeader {
    u32 magic_00;
    u32 pad_04;
    s32 first_08;
    s32 second_0C;
    u32 group_magic_10;
    u32 group_count_14;
} DisplayListOpenRecordingHeader;

typedef struct DisplayListOpenRecordingGroup {
    u32 magic_00;
    u32 count_04;
} DisplayListOpenRecordingGroup;

typedef struct DisplayListOpenRecordingState {
    u8 pad_00[0x48];
    s32 current_48;
} DisplayListOpenRecordingState;

extern DisplayListOpenRecordingState render_state_current;
extern s32 draw_pass;
extern s32 loaded_projection;
extern s32 loaded_position_matrix;
extern u8 *display_list_memory;
extern s32 display_list_memory_size;
extern u8 *display_list_open_block;
extern u8 **display_list_open_span;
extern u8 *display_list_header;
extern s32 display_list_drawn;

extern void DCInvalidateRange(void *start, u32 length);
extern void block_fill_bytes(void *dst, int value, int count);
extern void fn_80251D80(u8 *start, s32 length);

void display_list_open_first_recording(DisplayListOpenRecordingHeader *header, s32 size, s32 mode)
{
    u8 *table;
    DisplayListOpenRecordingGroup *group;
    u32 slack;
    u8 *origin;
    u8 *base;
    u8 *buffer;
    u8 *aligned;

    loaded_projection = 2;
    loaded_position_matrix = 5;
    render_state_current.current_48 = -1;
    display_list_memory = (u8 *)header;
    display_list_memory_size = size;
    draw_pass = mode;
    if (header != 0 && size != 0) {
        DCInvalidateRange(header, size);
        display_list_header = (u8 *)header;
        header->magic_00 = 0x4E47444C;
        header->second_0C = header->first_08 = -1;
        base = (u8 *)header;
        group = (DisplayListOpenRecordingGroup *)(base + 0x10);
        display_list_open_block = (u8 *)group;
        group->magic_00 = 0x4E474744;
        group->count_04 = 0;
        origin = (u8 *)group;
        table = (u8 *)group + 0x10;
        display_list_open_span = (u8 **)table;
        buffer = table + 0x10;
        slack = (u32)buffer & 0x1F;
        block_fill_bytes(buffer, 0, slack);
        aligned = buffer + slack;
        *display_list_open_span = aligned;
        fn_80251D80(aligned, size - (base - origin) - (aligned - origin));
        render_state_current.current_48 = -1;
        display_list_drawn = 0;
    }
}
