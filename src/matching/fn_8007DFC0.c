typedef signed short s16;
typedef unsigned short u16;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleStageNodeCreateKind4WordPair {
    u32 first;
    u32 second;
} BattleStageNodeCreateKind4WordPair;

typedef struct BattleStageNodeCreateKind4Command {
    s16 opcode_00;
    s16 index_02;
    BattleStageNodeCreateKind4WordPair values_04[8];
} BattleStageNodeCreateKind4Command;

typedef struct BattleStageNodeCreateKind4Record {
    void *value_00;
    u8 pad_04[0x48];
} BattleStageNodeCreateKind4Record;

typedef struct BattleStageNodeCreateKind4Task {
    u8 pad_00[0x0C];
    BattleStageNodeCreateKind4Command *command_0C;
} BattleStageNodeCreateKind4Task;

typedef struct BattleStageNodeCreateKind4TableEntry {
    BattleStageNodeCreateKind4Record *items_00;
    u8 pad_04[8];
    u8 count_0C;
    u8 pad_0D[4];
} BattleStageNodeCreateKind4TableEntry;

typedef struct BattleStageNodeCreateKind4State {
    u8 pad_00[0x20];
    u32 table_index_20;
    u8 pad_24[4];
    BattleStageNodeCreateKind4TableEntry *table_28;
} BattleStageNodeCreateKind4State;

typedef struct BattleStageNodeCreateKind4Inner {
    u32 value_00;
    s16 state_04;
    s16 value_06;
    u32 value_08;
    BattleStageNodeCreateKind4WordPair values_0C[8];
} BattleStageNodeCreateKind4Inner;

typedef struct BattleStageNodeCreateKind4Payload {
    void *value_00;
    u8 pad_04[0x48];
    BattleStageNodeCreateKind4Inner *inner_4C;
} BattleStageNodeCreateKind4Payload;

typedef struct BattleStageNodeCreateKind4Node {
    u8 pad_00[0x24];
    BattleStageNodeCreateKind4Payload *payload_24;
} BattleStageNodeCreateKind4Node;

extern BattleStageNodeCreateKind4State battle_stage_state;
extern void *task_layer4;

extern void *battle_task_kind_callback(int size);
extern BattleStageNodeCreateKind4Node *task_set_task(void *owner, void *callback);
extern void arena_allocate_filled(void *out, int size, int value);
extern void *ninja_tree_nth_node_preorder(void *arg0, u16 arg1);

void battle_stage_node_create_kind4(BattleStageNodeCreateKind4Task *task) {
    BattleStageNodeCreateKind4Command *command;
    BattleStageNodeCreateKind4State *state;
    BattleStageNodeCreateKind4Node *node;
    BattleStageNodeCreateKind4Payload *payload;
    BattleStageNodeCreateKind4Inner *inner;

    state = &battle_stage_state;
    command = task->command_0C;

    if (command->opcode_00 >= state->table_28[state->table_index_20].count_0C) {
        return;
    }

    node = task_set_task(task_layer4, battle_task_kind_callback(4));
    arena_allocate_filled(&node->payload_24, 0x58, 0);
    payload = node->payload_24;
    payload->value_00 = ninja_tree_nth_node_preorder(
        state->table_28[state->table_index_20].items_00[command->opcode_00]
            .value_00,
        (u16)command->index_02);
    arena_allocate_filled(&payload->inner_4C, 0x4C, 0);
    inner = payload->inner_4C;
    inner->values_0C[0] = command->values_04[0];
    inner->values_0C[1] = command->values_04[1];
    inner->values_0C[2] = command->values_04[2];
    inner->values_0C[3] = command->values_04[3];
    inner->values_0C[4] = command->values_04[4];
    inner->values_0C[5] = command->values_04[5];
    inner->values_0C[6] = command->values_04[6];
    inner->values_0C[7] = command->values_04[7];
    payload->inner_4C->state_04 = -1;
}
