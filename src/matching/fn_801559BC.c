typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef void (*Fn801559BCHandler)(s32 count, u32 *values);

typedef struct ShipScriptFloatCommandDispatchRecord {
    u32 words[128];
} ShipScriptFloatCommandDispatchRecord;

extern const ShipScriptFloatCommandDispatchRecord ship_float_command_records;
extern Fn801559BCHandler ship_script_float_handlers[4];
extern f32 script_eval_expression(u8 **cursor);

void ship_script_float_command_dispatch(u8 *cursor)
{
    u8 *startCursor;
    ShipScriptFloatCommandDispatchRecord record;
    s32 i;
    s32 count;

    record = ship_float_command_records;
    startCursor = cursor;
    cursor = startCursor + 4;
    count = *(s32 *)startCursor;

    for (i = 0; i < count; i++) {
        *(f32 *)&record.words[i] = script_eval_expression(&cursor);
    }

    ship_script_float_handlers[(s32)*(f32 *)&record.words[0]](count - 1, &record.words[1]);
}
