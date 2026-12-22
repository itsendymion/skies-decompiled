typedef unsigned short u16;
typedef unsigned int u32;
typedef signed short s16;
typedef signed int s32;

typedef struct ScriptCreateObjectsTag1eAllSlotsInput {
    u32 field_00;
    u32 field_04;
    u32 field_08;
    u32 field_0C;
    u32 field_10;
} ScriptCreateObjectsTag1eAllSlotsInput;

typedef struct ScriptCreateObjectsTag1eAllSlotsRecord {
    s32 active;
    u32 field_04;
    u32 field_08;
    void *object;
    u16 field_10;
    u16 field_12;
    u32 field_14;
    u32 field_18;
    ScriptCreateObjectsTag1eAllSlotsInput *cursor_1C;
    u32 field_20;
    u32 field_24;
    u32 field_28;
    u32 field_2C;
    u32 field_30;
} ScriptCreateObjectsTag1eAllSlotsRecord;

typedef struct ScriptCreateObjectsTag1eAllSlotsGlobal {
    u32 fields_00[6];
    struct {
        s32 active;
        u32 field_04;
    } entries[0x100];
} ScriptCreateObjectsTag1eAllSlotsGlobal;

extern ScriptCreateObjectsTag1eAllSlotsGlobal field_script_state;
extern ScriptCreateObjectsTag1eAllSlotsInput script_create_command_template;
extern s16 script_cmd_create_objects_tag1e(u32 flags, ScriptCreateObjectsTag1eAllSlotsRecord *record);
extern int script_task_record_insert(ScriptCreateObjectsTag1eAllSlotsRecord *record);

void script_create_objects_tag1e_all_slots(u32 arg0, u32 arg1)
{
    ScriptCreateObjectsTag1eAllSlotsRecord record;
    ScriptCreateObjectsTag1eAllSlotsInput input;
    s32 index;

    for (index = 0; index < 0x100; index++) {
        if (field_script_state.entries[index].active != 0) {
            input = script_create_command_template;
            record.cursor_1C = &input;
            input.field_00 = arg0;
            input.field_04 = arg1 + 0x08000000;
            input.field_0C = index + 0x08000000;

            record.field_30 = 0;
            record.field_18 = arg0;
            if (script_cmd_create_objects_tag1e(1, &record) == 1) {
                record.active = 1;
                record.field_10 = 0;
                record.field_08 = 0;
                script_task_record_insert(&record);
            }
        }
    }
}
