typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct ScptTaskRecord {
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
} ScptTaskRecord;

typedef struct ScptTaskGlobal {
    u8 pad_00[0x0A];
    s16 activeCount;
    u8 pad_0C[4];
    ScptTaskRecord *records;
} ScptTaskGlobal;

typedef struct ScptTaskCallbackEntry {
    u32 flags;
    u16 kind;
    u8 pad_06[2];
    s16 (*handler)(s32 message, ScptTaskRecord *record);
} ScptTaskCallbackEntry;

typedef struct ScptTaskTarget {
    u8 pad_00[0x168];
    u16 state;
} ScptTaskTarget;

typedef struct ScptTaskLink {
    u8 pad_00[8];
    ScptTaskTarget *target;
} ScptTaskLink;

typedef struct ScptEntity {
    u8 pad_00[0x1D8];
    ScptTaskLink *link;
} ScptEntity;

typedef struct ScptTaskLookup {
    u8 pad_00[0x24];
    ScptEntity *entity;
} ScptTaskLookup;

extern ScptTaskGlobal field_script_state;
extern ScptTaskCallbackEntry script_opcode_table[];
extern ScptEntity *player_actor;
extern char script_record_free_message[];
extern char script_task_destruct_message[];

extern ScptTaskLookup *field_index_spawned_object(u32 identifier);
extern int field_record_remove(u32 kind, u32 id, u32 value);
extern void arena_free_list0(void *object);
extern void debug_print_compiled_out(char *format, ...);

/* "scptDestruct": release one script record slot. */
static inline void DestructRecord(u16 index)
{
    if (index < 0x100) {
        ScptTaskRecord *record = &field_script_state.records[index];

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

/* Send message 8 to the task, detach the owner's target, release the slot. */
void script_task_destruct_detach(s32 index, ScptEntity *owner)
{
    if (script_opcode_table[field_script_state.records[index].callbackIndex]
            .handler(8, &field_script_state.records[index]) != 1) {
        return;
    }
    if (field_script_state.records[index].mode == 1 && owner != 0 &&
        owner->link != 0 && owner->link->target != 0) {
        owner->link->target->state = 0;
    }
    DestructRecord(index);
}
