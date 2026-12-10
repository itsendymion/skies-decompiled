typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct Fn80210B44Record {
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
} Fn80210B44Record;

typedef struct Fn80210B44Global {
    u8 pad_00[0x0A];
    s16 activeCount;
    u8 pad_0C[4];
    Fn80210B44Record *records;
} Fn80210B44Global;

typedef struct Fn80210B44CallbackEntry {
    u32 flags;
    u16 kind;
    u8 pad_06[2];
    s16 (*handler)(s32 message, Fn80210B44Record *record);
} Fn80210B44CallbackEntry;

typedef struct Fn80210B44Target {
    u8 pad_00[0x168];
    u16 state;
} Fn80210B44Target;

typedef struct Fn80210B44Link {
    u8 pad_00[8];
    Fn80210B44Target *target;
} Fn80210B44Link;

typedef struct Fn80210B44Entity {
    u8 pad_00[0x1D8];
    Fn80210B44Link *link;
} Fn80210B44Entity;

typedef struct Fn80210B44Lookup {
    u8 pad_00[0x24];
    Fn80210B44Entity *entity;
} Fn80210B44Lookup;

extern Fn80210B44Global field_script_state;
extern Fn80210B44CallbackEntry script_opcode_table[];
extern Fn80210B44Entity *player_actor;
extern char lbl_802D66B0[];
extern char lbl_802D66E4[];

extern Fn80210B44Lookup *field_index_spawned_object(u32 identifier);
extern int field_record_remove(u32 kind, u32 id, u32 value);
extern void arena_free_list0(void *object);
extern void debug_print_compiled_out(char *format, ...);

/* "scptDestruct": release one script record slot. */
static inline void DestructRecord(u16 index)
{
    if (index < 0x100) {
        Fn80210B44Record *record = &field_script_state.records[index];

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
        debug_print_compiled_out(lbl_802D66B0, index);
    }
}

/* "scptTskDestruct": send message 8 to the task, detach its entity, release it. */
void script_task_destruct(s32 index)
{
    Fn80210B44Entity *entity;
    Fn80210B44Lookup *lookup;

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
                debug_print_compiled_out(lbl_802D66E4,
                            field_script_state.records[index].identifier);
            }
        }
        if (entity != 0 && entity->link != 0 && entity->link->target != 0) {
            entity->link->target->state = 0;
        }
    }
    DestructRecord(index);
}
