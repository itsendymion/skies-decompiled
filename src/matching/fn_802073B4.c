typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct Context {
    u8 pad_00[0x1C];
    u8 *cursor_1C;
} Context;

typedef struct RelativeRecord {
    u32 pad_0;
    u32 offset_4;
} RelativeRecord;

extern void warp_request_stage_unparsed(void *object);

s32 script_cmd_warp_request_stage(u32 flags, Context *context)
{
    u16 options = flags;

    if ((flags & 1) != 0) {
        RelativeRecord *record = (RelativeRecord *)context->cursor_1C;
        u32 relative_offset = record->offset_4;
        u8 *relative_base = (u8 *)&record->offset_4;

        warp_request_stage_unparsed(relative_base + relative_offset);
        context->cursor_1C = relative_base + 4;
    }
    if ((options & 8) != 0) {
        return 1;
    }
    return 0;
}
