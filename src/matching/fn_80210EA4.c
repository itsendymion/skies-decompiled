typedef unsigned char u8;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct ScriptTasksDestroyKindRecord {
    s32 active;
    u8 pad_04[0x14];
    u32 callbackIndex;
    u8 pad_1C[4];
    u32 type;
    u32 identifier;
    u8 pad_28[0x0C];
} ScriptTasksDestroyKindRecord;

typedef struct ScriptTasksDestroyKindGlobal {
    u8 pad_00[0x10];
    ScriptTasksDestroyKindRecord *records;
} ScriptTasksDestroyKindGlobal;

typedef struct ScriptTasksDestroyKindCallbackEntry {
    u32 flags;
    u16 kind;
    u8 pad_06[6];
} ScriptTasksDestroyKindCallbackEntry;

typedef struct ScriptTasksDestroyKindLookup {
    u8 pad_00[0x24];
    void *entity;
} ScriptTasksDestroyKindLookup;

extern ScriptTasksDestroyKindGlobal field_script_state;
extern ScriptTasksDestroyKindCallbackEntry script_opcode_table[];
extern void *player_actor;
extern ScriptTasksDestroyKindLookup *field_index_spawned_object(u32 identifier);
extern void script_task_destruct(s32 index);

void script_tasks_destroy_kind(u32 identifier, s32 kind)
{
    u32 byteOffset;
    void *entity;
    s32 index;

    if ((u16)identifier == 0xFFFF) {
        entity = player_actor;
    } else {
        ScriptTasksDestroyKindLookup *lookup = field_index_spawned_object(identifier);

        if (lookup != 0) {
            entity = lookup->entity;
        }
    }

    if (entity != 0) {
        ScriptTasksDestroyKindGlobal *global = &field_script_state;

        index = 0;
        byteOffset = 0;
        do {
            ScriptTasksDestroyKindRecord *record =
                (ScriptTasksDestroyKindRecord *)((u8 *)global->records +
                                     byteOffset);

            if ((record->type == 6 || record->type == 9) &&
                (u16)identifier == (u16)record->identifier &&
                script_opcode_table[record->callbackIndex].kind == kind) {
                script_task_destruct(index);
            }
            index++;
            byteOffset += sizeof(ScriptTasksDestroyKindRecord);
        } while (index < 0x180);
    }
}
