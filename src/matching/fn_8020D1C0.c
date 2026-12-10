typedef int s32;
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef float f32;

extern f32 lbl_8034C248;
extern f32 script_eval_expression(u8 **cursor);
extern void warp_entry_ids_set(s32 first, s32 second);

s32 script_cmd_set_warp_entry_ids(u32 flags, void *state) {
    u8 *cursor;
    s32 first;
    s32 second;
    u16 masked_flags = flags;

    if (flags & 1) {
        cursor = (u8 *)(*(u32 *)((u8 *)state + 0x1C) + 4);
        if (lbl_8034C248 == *(f32 *)cursor) {
            cursor += 4;
            first = 0x7FFFFFFF;
        } else {
            first = (s32)script_eval_expression(&cursor);
        }

        if (lbl_8034C248 == *(f32 *)cursor) {
            cursor += 4;
            second = 0x7FFFFFFF;
        } else {
            second = (s32)script_eval_expression(&cursor);
        }

        warp_entry_ids_set(first, second);
        *(u32 *)((u8 *)state + 0x1C) = (u32)cursor;
    }

    if (masked_flags & 8) {
        return 1;
    }
    return 0;
}
