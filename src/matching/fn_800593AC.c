typedef signed char s8;
typedef signed short s16;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleCharacterStartReadAheadRecord {
    u8 index_0;
    char pad_01[5];
    s16 first_6;
    s16 second_8;
} BattleCharacterStartReadAheadRecord;

typedef struct BattleCharacterStartReadAheadData {
    char pad_00[0x30];
    BattleCharacterStartReadAheadRecord *records_30;
} BattleCharacterStartReadAheadData;

typedef struct BattleCharacterStartReadAheadState {
    char pad_00[0x10];
    BattleCharacterStartReadAheadData *data_10;
    char pad_14[0x38];
    BattleCharacterStartReadAheadRecord *record_4C;
} BattleCharacterStartReadAheadState;

typedef struct BattleCharacterStartReadAheadObject {
    char pad_00[0x24];
    BattleCharacterStartReadAheadState *state_24;
} BattleCharacterStartReadAheadObject;

typedef struct BattleCharacterStartReadAheadSlot {
    char pad_00[4];
    s8 variant_4;
    char pad_05[0xB];
} BattleCharacterStartReadAheadSlot;

typedef struct BattleCharacterStartReadAheadGlobalState {
    s16 mode_0;
    s16 value_2;
} BattleCharacterStartReadAheadGlobalState;

typedef struct BattleCharacterStartReadAheadGlobalObject {
    char pad_00[0x24];
    BattleCharacterStartReadAheadGlobalState *state_24;
} BattleCharacterStartReadAheadGlobalObject;

typedef struct BattleCharacterStartReadAheadPayload {
    char name[0x10];
    s16 variant_10;
    char pad_12[6];
} BattleCharacterStartReadAheadPayload;

typedef struct BattleCharacterStartReadAheadNode {
    char pad_00[0x24];
    BattleCharacterStartReadAheadPayload *payload_24;
} BattleCharacterStartReadAheadNode;

typedef struct BattleCharacterStartReadAheadGlobals {
    char pad_00[0x6C];
    u32 flags_6C;
} BattleCharacterStartReadAheadGlobals;

extern BattleCharacterStartReadAheadSlot battle_slots[];
extern BattleCharacterStartReadAheadGlobalObject *battle_piece_tasks[];
extern BattleCharacterStartReadAheadGlobals battle_state;
extern void *task_layer4;

extern int battle_match_table_find(BattleCharacterStartReadAheadRecord *, int, int, s16, s16, s8,
                       BattleCharacterStartReadAheadRecord **);
extern int battle_character_model_name_format(char *, s16, s16);
extern int battle_resource_node_name_exists(const char *);
extern BattleCharacterStartReadAheadNode *task_set_task(void *, void (*)(void));
extern void battle_character_read_files_ahead(void);
extern void arena_allocate_filled(void *, int, int);
extern char *fn_8025F120(char *, const char *);

int battle_character_start_read_ahead(BattleCharacterStartReadAheadObject *object) {
    BattleCharacterStartReadAheadRecord *record = object->state_24->record_4C;
    s8 variant;
    BattleCharacterStartReadAheadRecord *match;
    char name[0x18];

    if (battle_match_table_find(object->state_24->data_10->records_30,
                    record->first_6, record->second_8,
                    0x49, 3, 2, &match) != 0) {
        variant = battle_slots[(s8)record->index_0].variant_4;
        if (battle_piece_tasks[variant] != 0) {
            BattleCharacterStartReadAheadGlobalState *global_state = battle_piece_tasks[variant]->state_24;
            battle_character_model_name_format(name, global_state->value_2,
                        global_state->mode_0);
        }

        if (battle_resource_node_name_exists(name) != 0) {
            return 0;
        }

        {
            BattleCharacterStartReadAheadNode *node = task_set_task(task_layer4, battle_character_read_files_ahead);
            arena_allocate_filled(&node->payload_24, 0x18, 0);
            fn_8025F120(node->payload_24->name, name);
            node->payload_24->variant_10 = variant;
            battle_state.flags_6C |= 0x80000000;
        }
        return 1;
    }

    return 0;
}
