typedef signed short s16;
typedef unsigned short u16;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleStageNodeCreateKind5Command {
    s16 opcode_00;
    s16 index_02;
    s16 state_04;
    s16 value_06;
} BattleStageNodeCreateKind5Command;

typedef struct BattleStageNodeCreateKind5Record {
    void *value_00;
    u8 pad_04[0x48];
} BattleStageNodeCreateKind5Record;

typedef struct BattleStageNodeCreateKind5Task {
    u8 pad_00[0x0C];
    BattleStageNodeCreateKind5Command *command_0C;
} BattleStageNodeCreateKind5Task;

typedef struct BattleStageNodeCreateKind5TableEntry {
    BattleStageNodeCreateKind5Record *items_00;
    u8 pad_04[8];
    u8 count_0C;
    u8 pad_0D[4];
} BattleStageNodeCreateKind5TableEntry;

typedef struct BattleStageNodeCreateKind5State {
    u8 pad_00[0x20];
    u32 table_index_20;
    u8 pad_24[4];
    BattleStageNodeCreateKind5TableEntry *table_28;
} BattleStageNodeCreateKind5State;

typedef struct BattleStageNodeCreateKind5Inner {
    u32 value_00;
    s16 state_04;
    s16 value_06;
} BattleStageNodeCreateKind5Inner;

typedef struct BattleStageNodeCreateKind5Payload {
    void *value_00;
    u8 pad_04[0x48];
    BattleStageNodeCreateKind5Inner *inner_4C;
} BattleStageNodeCreateKind5Payload;

typedef struct BattleStageNodeCreateKind5Node {
    u8 pad_00[0x24];
    BattleStageNodeCreateKind5Payload *payload_24;
} BattleStageNodeCreateKind5Node;

extern BattleStageNodeCreateKind5State battle_stage_state;
extern void *task_layer4;

extern void *battle_task_kind_callback(int size);
extern BattleStageNodeCreateKind5Node *task_set_task(void *owner, void *callback);
extern void arena_allocate_filled(void *out, int size, int value);
extern void *ninja_tree_nth_node_preorder(void *arg0, u16 arg1);

void battle_stage_node_create_kind5(BattleStageNodeCreateKind5Task *task) {
    BattleStageNodeCreateKind5Command *command;
    BattleStageNodeCreateKind5State *state;
    BattleStageNodeCreateKind5Node *node;
    BattleStageNodeCreateKind5Payload *payload;

    state = &battle_stage_state;
    command = task->command_0C;

    if (command->opcode_00 >= state->table_28[state->table_index_20].count_0C) {
        return;
    }

    node = task_set_task(task_layer4, battle_task_kind_callback(5));
    arena_allocate_filled(&node->payload_24, 0x58, 0);
    payload = node->payload_24;
    payload->value_00 = ninja_tree_nth_node_preorder(
        state->table_28[state->table_index_20].items_00[command->opcode_00]
            .value_00,
        (u16)command->index_02);
    arena_allocate_filled(&payload->inner_4C, 8, 0);
    payload->inner_4C->state_04 = command->state_04;
    payload->inner_4C->value_06 = command->value_06;
}
