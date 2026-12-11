typedef unsigned char u8;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct ScriptTasksDestroyBulkRecord {
    s32 active;
    u8 pad_04[0x14];
    u32 callbackIndex;
    u8 pad_1C[0x18];
} ScriptTasksDestroyBulkRecord;

typedef struct ScriptTasksDestroyBulkGlobal {
    u8 pad_00[0x10];
    ScriptTasksDestroyBulkRecord *records;
} ScriptTasksDestroyBulkGlobal;

typedef struct ScriptTasksDestroyBulkCallbackEntry {
    u32 flags;
    u16 kind;
    u8 pad_06[6];
} ScriptTasksDestroyBulkCallbackEntry;

extern ScriptTasksDestroyBulkGlobal field_script_state;
extern ScriptTasksDestroyBulkCallbackEntry script_opcode_table[];
extern void script_task_destruct(u32 index);

void script_tasks_destroy_bulk(void *unused)
{
    u32 byteOffset;
    s32 index;

    byteOffset = 0;
    index = 0;
    do {
        ScriptTasksDestroyBulkRecord *record =
            (ScriptTasksDestroyBulkRecord *)((u8 *)field_script_state.records + byteOffset);

        if (record->active == 1 &&
            script_opcode_table[record->callbackIndex].kind == 0xFFFE) {
            script_task_destruct(index);
        }
        index++;
        byteOffset += sizeof(ScriptTasksDestroyBulkRecord);
    } while (index < 0x180);
}
