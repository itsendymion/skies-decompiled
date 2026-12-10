typedef signed short s16;
typedef unsigned short u16;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Fn8007DFC0WordPair {
    u32 first;
    u32 second;
} Fn8007DFC0WordPair;

typedef struct Fn8007DFC0Command {
    s16 opcode_00;
    s16 index_02;
    Fn8007DFC0WordPair values_04[8];
} Fn8007DFC0Command;

typedef struct Fn8007DFC0Record {
    void *value_00;
    u8 pad_04[0x48];
} Fn8007DFC0Record;

typedef struct Fn8007DFC0Task {
    u8 pad_00[0x0C];
    Fn8007DFC0Command *command_0C;
} Fn8007DFC0Task;

typedef struct Fn8007DFC0TableEntry {
    Fn8007DFC0Record *items_00;
    u8 pad_04[8];
    u8 count_0C;
    u8 pad_0D[4];
} Fn8007DFC0TableEntry;

typedef struct Fn8007DFC0State {
    u8 pad_00[0x20];
    u32 table_index_20;
    u8 pad_24[4];
    Fn8007DFC0TableEntry *table_28;
} Fn8007DFC0State;

typedef struct Fn8007DFC0Inner {
    u32 value_00;
    s16 state_04;
    s16 value_06;
    u32 value_08;
    Fn8007DFC0WordPair values_0C[8];
} Fn8007DFC0Inner;

typedef struct Fn8007DFC0Payload {
    void *value_00;
    u8 pad_04[0x48];
    Fn8007DFC0Inner *inner_4C;
} Fn8007DFC0Payload;

typedef struct Fn8007DFC0Node {
    u8 pad_00[0x24];
    Fn8007DFC0Payload *payload_24;
} Fn8007DFC0Node;

extern Fn8007DFC0State battle_stage_state;
extern void *task_layer4;

extern void *battle_task_kind_callback(int size);
extern Fn8007DFC0Node *task_set_task(void *owner, void *callback);
extern void arena_allocate_filled(void *out, int size, int value);
extern void *ninja_tree_nth_node_preorder(void *arg0, u16 arg1);

void battle_stage_node_create_kind4(Fn8007DFC0Task *task) {
    Fn8007DFC0Command *command;
    Fn8007DFC0State *state;
    Fn8007DFC0Node *node;
    Fn8007DFC0Payload *payload;
    Fn8007DFC0Inner *inner;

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
