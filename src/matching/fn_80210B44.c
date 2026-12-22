typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct ScriptTaskDestructRecord {
    s32 active;
    u8 pad_04[4];
    s32 mode;
    u8 pad_0C[0x0C];
    u32 callbackIndex;
    u8 pad_1C[4];
    u32 type;
    u32 identifier;
    u32 value;
    u8 pad_2C[4];
    void *object;
} ScriptTaskDestructRecord;

typedef struct ScriptTaskDestructGlobal {
    u8 pad_00[0x0A];
    s16 activeCount;
    u8 pad_0C[4];
    ScriptTaskDestructRecord *records;
} ScriptTaskDestructGlobal;

typedef struct ScriptTaskDestructCallbackEntry {
    u32 flags;
    u16 kind;
    u8 pad_06[2];
    s16 (*handler)(s32 message, ScriptTaskDestructRecord *record);
} ScriptTaskDestructCallbackEntry;

typedef struct ScriptTaskDestructTarget {
    u8 pad_00[0x168];
    u16 state;
} ScriptTaskDestructTarget;

typedef struct ScriptTaskDestructLink {
    u8 pad_00[8];
    ScriptTaskDestructTarget *target;
} ScriptTaskDestructLink;

typedef struct ScriptTaskDestructEntity {
    u8 pad_00[0x1D8];
    ScriptTaskDestructLink *link;
} ScriptTaskDestructEntity;

typedef struct ScriptTaskDestructLookup {
    u8 pad_00[0x24];
    ScriptTaskDestructEntity *entity;
} ScriptTaskDestructLookup;

extern ScriptTaskDestructGlobal field_script_state;
extern ScriptTaskDestructCallbackEntry script_opcode_table[];
extern ScriptTaskDestructEntity *player_actor;
extern char script_record_free_message[];
extern char script_task_destruct_message[];

extern ScriptTaskDestructLookup *field_index_spawned_object(u32 identifier);
extern int field_record_remove(u32 kind, u32 id, u32 value);
extern void arena_free_list0(void *object);
extern void debug_print_compiled_out(char *format, ...);

/* "scptDestruct": release one script record slot. */
static inline void DestructRecord(u16 index)
{
    if (index < 0x100) {
        ScriptTaskDestructRecord *record = &field_script_state.records[index];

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

/* "scptTskDestruct": send message 8 to the task, detach its entity, release it. */
void script_task_destruct(s32 index)
{
    ScriptTaskDestructEntity *entity;
    ScriptTaskDestructLookup *lookup;

    if (script_opcode_table[field_script_state.records[index].callbackIndex]
            .handler(8, &field_script_state.records[index]) != 1) {
        return;
    }
    if (field_script_state.records[index].mode == 1) {
        if ((u16)field_script_state.records[index].identifier == 0xFFFF) {
            entity = player_actor;
        } else {
            lookup = field_index_spawned_object(field_script_state.records[index].identifier);
            if (lookup != 0) {
                entity = lookup->entity;
            } else {
                debug_print_compiled_out(script_task_destruct_message,
                            field_script_state.records[index].identifier);
            }
        }
        if (entity != 0 && entity->link != 0 && entity->link->target != 0) {
            entity->link->target->state = 0;
        }
    }
    DestructRecord(index);
}
