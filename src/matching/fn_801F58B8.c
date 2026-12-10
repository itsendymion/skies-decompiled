#include "battle/boot/entry_init.h"

extern const f32 lbl_8034C168;
extern f32 script_eval_expression(u8** cursor);

s32 script_cmd_take_item(s32 arg0, u8* arg1) {
    u8* cursor;
    f32 sentinel;
    s32 value;

    sentinel = lbl_8034C168;
    cursor = *(u8**)(arg1 + 0x1C);
    cursor += 4;
    if (sentinel == *(f32*)cursor) {
        cursor += 4;
        value = 0x7FFFFFFF;
    } else {
        value = script_eval_expression(&cursor);
    }
    *(u8**)(arg1 + 0x1C) = cursor;
    inventory_take_item((s16)value);
    return 0;
}
