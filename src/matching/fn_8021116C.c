typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;

typedef struct ScriptTaskUsesCallbackRecord {
    s32 active;
    u8 pad_04[0x14];
    u32 callbackIndex;
    u8 pad_1C[0x18];
} ScriptTaskUsesCallbackRecord;

typedef struct ScriptTaskUsesCallbackGlobal {
    u8 pad_00[0x10];
    ScriptTaskUsesCallbackRecord *records;
} ScriptTaskUsesCallbackGlobal;

extern ScriptTaskUsesCallbackGlobal field_script_state;

int script_task_uses_callback(u32 callbackIndex)
{
    u32 index;

    for (index = 0; index < 0x180; index++) {
        if (field_script_state.records[index].active != 0 &&
            field_script_state.records[index].callbackIndex == callbackIndex) {
            return 1;
        }
    }
    return 0;
}
