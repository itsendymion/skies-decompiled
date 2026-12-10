typedef signed short s16;
typedef unsigned short u16;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Fn8007DEE0Command {
    s16 opcode_00;
    s16 index_02;
    s16 state_04;
    s16 value_06;
} Fn8007DEE0Command;

typedef struct Fn8007DEE0Record {
    void *value_00;
    u8 pad_04[0x48];
} Fn8007DEE0Record;

typedef struct Fn8007DEE0Task {
    u8 pad_00[0x0C];
    Fn8007DEE0Command *command_0C;
} Fn8007DEE0Task;

typedef struct Fn8007DEE0TableEntry {
    Fn8007DEE0Record *items_00;
    u8 pad_04[8];
    u8 count_0C;
    u8 pad_0D[4];
} Fn8007DEE0TableEntry;

typedef struct Fn8007DEE0State {
    u8 pad_00[0x20];
    u32 table_index_20;
    u8 pad_24[4];
    Fn8007DEE0TableEntry *table_28;
} Fn8007DEE0State;

typedef struct Fn8007DEE0Inner {
    u32 value_00;
    s16 state_04;
    s16 value_06;
} Fn8007DEE0Inner;

typedef struct Fn8007DEE0Payload {
    void *value_00;
    u8 pad_04[0x48];
    Fn8007DEE0Inner *inner_4C;
} Fn8007DEE0Payload;

typedef struct Fn8007DEE0Node {
    u8 pad_00[0x24];
    Fn8007DEE0Payload *payload_24;
} Fn8007DEE0Node;

extern Fn8007DEE0State battle_stage_state;
extern void *task_layer4;

extern void *battle_task_kind_callback(int size);
extern Fn8007DEE0Node *task_set_task(void *owner, void *callback);
extern void arena_allocate_filled(void *out, int size, int value);
extern void *ninja_tree_nth_node_preorder(void *arg0, u16 arg1);

void battle_stage_node_create_kind5(Fn8007DEE0Task *task) {
    Fn8007DEE0Command *command;
    Fn8007DEE0State *state;
    Fn8007DEE0Node *node;
    Fn8007DEE0Payload *payload;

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
