typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct Fn80207428Context {
    u8 pad_00[0x1C];
    u8* cursor;
} Fn80207428Context;

typedef struct Fn80207428RelativeRecord {
    u32 pad_0;
    u32 offset;
} Fn80207428RelativeRecord;

extern s32 field_left_for_stage;

extern void warp_request_stage_unparsed(void* object);
extern void script_set_variable15(s32 value);

s32 script_cmd_start_object_done(u32 flags, Fn80207428Context* context) {
    u16 options;

    options = flags;
    if ((flags & 1) != 0) {
        Fn80207428RelativeRecord* record;
        u32 relative_offset;
        u8* relative_base;

        record = (Fn80207428RelativeRecord*)context->cursor;
        relative_offset = record->offset;
        relative_base = (u8*)&record->offset;
        warp_request_stage_unparsed(relative_base + relative_offset);
        context->cursor = relative_base + 4;
        script_set_variable15(40000);
        field_left_for_stage = 1;
    }

    if ((options & 8) != 0) {
        return 1;
    }
    return 0;
}
