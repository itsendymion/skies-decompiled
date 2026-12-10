typedef signed char s8;
typedef signed short s16;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Fn800593ACRecord {
    u8 index_0;
    char pad_01[5];
    s16 first_6;
    s16 second_8;
} Fn800593ACRecord;

typedef struct Fn800593ACData {
    char pad_00[0x30];
    Fn800593ACRecord *records_30;
} Fn800593ACData;

typedef struct Fn800593ACState {
    char pad_00[0x10];
    Fn800593ACData *data_10;
    char pad_14[0x38];
    Fn800593ACRecord *record_4C;
} Fn800593ACState;

typedef struct Fn800593ACObject {
    char pad_00[0x24];
    Fn800593ACState *state_24;
} Fn800593ACObject;

typedef struct Fn800593ACSlot {
    char pad_00[4];
    s8 variant_4;
    char pad_05[0xB];
} Fn800593ACSlot;

typedef struct Fn800593ACGlobalState {
    s16 mode_0;
    s16 value_2;
} Fn800593ACGlobalState;

typedef struct Fn800593ACGlobalObject {
    char pad_00[0x24];
    Fn800593ACGlobalState *state_24;
} Fn800593ACGlobalObject;

typedef struct Fn800593ACPayload {
    char name[0x10];
    s16 variant_10;
    char pad_12[6];
} Fn800593ACPayload;

typedef struct Fn800593ACNode {
    char pad_00[0x24];
    Fn800593ACPayload *payload_24;
} Fn800593ACNode;

typedef struct Fn800593ACGlobals {
    char pad_00[0x6C];
    u32 flags_6C;
} Fn800593ACGlobals;

extern Fn800593ACSlot battle_slots[];
extern Fn800593ACGlobalObject *battle_piece_tasks[];
extern Fn800593ACGlobals battle_state;
extern void *task_layer4;

extern int battle_match_table_find(Fn800593ACRecord *, int, int, s16, s16, s8,
                       Fn800593ACRecord **);
extern int battle_character_model_name_format(char *, s16, s16);
extern int battle_resource_node_name_exists(const char *);
extern Fn800593ACNode *task_set_task(void *, void (*)(void));
extern void battle_character_read_files_ahead(void);
extern void arena_allocate_filled(void *, int, int);
extern char *fn_8025F120(char *, const char *);

int battle_character_start_read_ahead(Fn800593ACObject *object) {
    Fn800593ACRecord *record = object->state_24->record_4C;
    s8 variant;
    Fn800593ACRecord *match;
    char name[0x18];

    if (battle_match_table_find(object->state_24->data_10->records_30,
                    record->first_6, record->second_8,
                    0x49, 3, 2, &match) != 0) {
        variant = battle_slots[(s8)record->index_0].variant_4;
        if (battle_piece_tasks[variant] != 0) {
            Fn800593ACGlobalState *global_state = battle_piece_tasks[variant]->state_24;
            battle_character_model_name_format(name, global_state->value_2,
                        global_state->mode_0);
        }

        if (battle_resource_node_name_exists(name) != 0) {
            return 0;
        }

        {
            Fn800593ACNode *node = task_set_task(task_layer4, battle_character_read_files_ahead);
            arena_allocate_filled(&node->payload_24, 0x18, 0);
            fn_8025F120(node->payload_24->name, name);
            node->payload_24->variant_10 = variant;
            battle_state.flags_6C |= 0x80000000;
        }
        return 1;
    }

    return 0;
}
