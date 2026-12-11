typedef unsigned char u8;
typedef signed short s16;
typedef unsigned int u32;

typedef struct ScriptMessageShowTextRecord {
    u32 field_00;
    u8 pad_04[0x0C];
    unsigned short field_10;
    u8 pad_12[0x06];
    u32 field_18;
    u32 field_1C;
    u8 pad_20[0x10];
    void *field_30;
} ScriptMessageShowTextRecord;

typedef struct ScriptMessageShowTextObject {
    u32 field_00;
    u32 field_04;
    char *field_08;
} ScriptMessageShowTextObject;

typedef struct ScriptMessageShowTextGlobal {
    u8 pad_00[8];
    s16 field_08;
    u8 pad_0A[0x15BE];
    u32 field_15C8;
} ScriptMessageShowTextGlobal;

extern char script_message_text_copy[];
extern ScriptMessageShowTextGlobal field_script_state;
extern void fn_8025F120(char *dest, const char *source);
extern ScriptMessageShowTextObject *arena_allocate_counted_list0(u32 count, u32 size);
extern void script_command_post_object_unlinked(ScriptMessageShowTextRecord *record, u32 type, u32 arg2,
                        u32 arg3, s16 value, ScriptMessageShowTextObject *object);
extern void script_task_record_insert(ScriptMessageShowTextRecord *record);

int script_message_show_text(const char *source)
{
    ScriptMessageShowTextRecord record;
    ScriptMessageShowTextObject *object;

    if (source == 0) {
        return 0;
    }

    fn_8025F120(script_message_text_copy, source);
    object = arena_allocate_counted_list0(1, 0x0C);
    if (object == 0) {
        return 0;
    }

    record.field_30 = object;
    object->field_00 = 0;
    object->field_08 = script_message_text_copy;
    script_command_post_object_unlinked(&record, 5, 0, 0, field_script_state.field_08, object);
    record.field_18 = 0x18;
    record.field_00 = 1;
    record.field_1C = 0;
    record.field_10 = 0;
    script_task_record_insert(&record);
    field_script_state.field_15C8 = 1;
    return 1;
}
