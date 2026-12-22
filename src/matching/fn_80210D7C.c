typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct ScriptTaskDestructByIdRecord {
    s32 active;
    u8 pad_04[0x1C];
    u32 type;
    u32 identifier;
    u32 value;
    u8 pad_2C[4];
    void *object;
} ScriptTaskDestructByIdRecord;

typedef struct ScriptTaskDestructByIdGlobal {
    u8 pad_00[0x0A];
    s16 activeCount;
    u8 pad_0C[4];
    ScriptTaskDestructByIdRecord *records;
} ScriptTaskDestructByIdGlobal;

extern ScriptTaskDestructByIdGlobal field_script_state;
extern char script_record_free_message[];
extern void *actor_find_by_id(u32 id);
extern int field_record_remove(u32 kind, u32 id, u32 value);
extern void arena_free_list0(void *object);
extern void debug_print_compiled_out(char *format, ...);

/* "scptDestruct": release one script record slot. */
static inline void DestructRecord(u16 index)
{
    if (index < 0x100) {
        ScriptTaskDestructByIdRecord *record = &field_script_state.records[index];

        if (record->type != 0 || record->value != 0) {
            field_record_remove(record->type, record->identifier, record->value);
            record->value = 0;
            record->type = 0;
        }
        record->active = 0;
        if (record->object != 0) {
            arena_free_list0(record->object);
            record->object = 0;
        }
        if (field_script_state.activeCount >= 1) {
            field_script_state.activeCount--;
        }
    } else {
        debug_print_compiled_out(script_record_free_message, index);
    }
}

void script_task_destruct_by_id(u32 identifier)
{
    u32 byteOffset;
    s32 index;

    if (field_script_state.records != 0 && actor_find_by_id((u16)identifier) != 0) {
        index = 0;
        byteOffset = 0;
        do {
            ScriptTaskDestructByIdRecord *record =
                (ScriptTaskDestructByIdRecord *)((u8 *)field_script_state.records + byteOffset);

            if ((record->type == 6 || record->type == 9) &&
                (u16)identifier == (u16)record->identifier) {
                DestructRecord(index);
            }
            index++;
            byteOffset += sizeof(ScriptTaskDestructByIdRecord);
        } while (index < 0x180);
    }
}
