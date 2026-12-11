typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct BattleStageRunCommandListRecord {
    void *model_00;
    u8 pad_04[0xC];
    void *resource_10;
    u8 pad_14[0x38];
} BattleStageRunCommandListRecord;

typedef struct BattleStageRunCommandListResource {
    u8 pad_00[0x8];
    u32 *data_08;
} BattleStageRunCommandListResource;

typedef struct BattleStageRunCommandListEntry {
    BattleStageRunCommandListRecord *records_00;
    BattleStageRunCommandListResource *resource_04;
    void **runtime_08;
    u8 count_0C;
    u8 pad_0D[0x3];
    void *extra_10;
} BattleStageRunCommandListEntry;

typedef struct BattleStageRunCommandListState {
    u8 pad_00[0x20];
    s32 selected_20;
    u32 field_24;
    BattleStageRunCommandListEntry *entries_28;
} BattleStageRunCommandListState;

typedef struct BattleStageRunCommandListCommand {
    s16 kind_00;
    s16 group_02;
    u8 pad_04[0x8];
    void *data_0C;
} BattleStageRunCommandListCommand;

typedef struct BattleStageRunCommandListBlock {
    u32 words[16];
} BattleStageRunCommandListBlock;

typedef struct BattleStageRunCommandListSpawn {
    s16 index_00;
    s16 key_02;
    BattleStageRunCommandListBlock block_04;
} BattleStageRunCommandListSpawn;

typedef struct BattleStageRunCommandListPair {
    s16 index_00;
    s16 key_02;
    s16 first_04;
    s16 second_06;
} BattleStageRunCommandListPair;

typedef struct BattleStageRunCommandListFloatEntry {
    s16 index_00;
    s16 pad_02;
    f32 value_04;
    s16 value_08;
} BattleStageRunCommandListFloatEntry;

typedef struct BattleStageRunCommandListFloatPair {
    s16 index_00;
    s16 pad_02;
    f32 first_04;
    f32 second_08;
} BattleStageRunCommandListFloatPair;

typedef struct BattleStageRunCommandListFive {
    s16 index_00;
    s16 key_02;
    s16 values_04[5];
} BattleStageRunCommandListFive;

typedef struct BattleStageRunCommandListShort {
    s16 index_00;
    s16 pad_02[3];
    s16 value_08;
} BattleStageRunCommandListShort;

typedef struct BattleStageRunCommandListPayloadA {
    u8 pad_00[0x4];
    s16 marker_04;
    u8 pad_06[0x6];
    BattleStageRunCommandListBlock block_0C;
} BattleStageRunCommandListPayloadA;

typedef struct BattleStageRunCommandListPayloadB {
    u8 pad_00[0x4];
    s16 first_04;
    s16 second_06;
} BattleStageRunCommandListPayloadB;

typedef struct BattleStageRunCommandListPayloadC {
    f32 value_00;
    s16 value_04;
    u8 pad_06[0x2];
    void *runtime_08;
} BattleStageRunCommandListPayloadC;

typedef struct BattleStageRunCommandListPayloadD {
    f32 first_00;
    f32 second_04;
    f32 third_08;
    void *runtime_0C;
} BattleStageRunCommandListPayloadD;

typedef struct BattleStageRunCommandListPayloadE {
    s16 values_00[5];
} BattleStageRunCommandListPayloadE;

typedef struct BattleStageRunCommandListPayloadF {
    void *runtime_00;
    s16 value_04;
} BattleStageRunCommandListPayloadF;

typedef union BattleStageRunCommandListPayload {
    BattleStageRunCommandListPayloadA *spawn;
    BattleStageRunCommandListPayloadB *pair;
    BattleStageRunCommandListPayloadC *scalar;
    BattleStageRunCommandListPayloadD *vector;
    BattleStageRunCommandListPayloadE *five;
    BattleStageRunCommandListPayloadF *single;
} BattleStageRunCommandListPayload;

typedef struct BattleStageRunCommandListInner {
    void *model_00;
    u8 pad_04[0x48];
    BattleStageRunCommandListPayload payload_4C;
} BattleStageRunCommandListInner;

typedef struct BattleStageRunCommandListObject {
    u8 pad_00[0x24];
    BattleStageRunCommandListInner *inner_24;
} BattleStageRunCommandListObject;

extern BattleStageRunCommandListState battle_stage_state;
extern void *task_layer4;
extern const f32 lbl_80348114;

extern void *arena_allocate_tracked(u32 size);
extern void battle_stage_object_create(u8 index);
extern void battle_stage_lights_start_list(void *data);
extern void *battle_stage_task_kind_callback(s32 kind);
extern BattleStageRunCommandListObject *task_set_task(void *pool, void *resource);
extern void arena_allocate_filled(void *out, u32 size, s32 arg);
extern void *ninja_tree_nth_node_preorder(void *model, u16 key);
extern void battle_stage_rotation_create(BattleStageRunCommandListCommand *command);
extern void battle_stage_effect_create_kind_b(BattleStageRunCommandListCommand *command);
extern void battle_stage_effect_create_kind_c(BattleStageRunCommandListCommand *command);

static inline void fn_8000C19C_load(BattleStageRunCommandListCommand *command) {
    BattleStageRunCommandListRecord *source;
    s32 i;

    battle_stage_state.entries_28[battle_stage_state.selected_20].count_0C =
        (u8)*battle_stage_state.entries_28[battle_stage_state.selected_20].resource_04->data_08;
    battle_stage_state.entries_28[battle_stage_state.selected_20].records_00 =
        arena_allocate_tracked(battle_stage_state.entries_28[battle_stage_state.selected_20].count_0C * 0x50);
    battle_stage_state.entries_28[battle_stage_state.selected_20].runtime_08 =
        (void **)(battle_stage_state.entries_28[battle_stage_state.selected_20].records_00 +
                  battle_stage_state.entries_28[battle_stage_state.selected_20].count_0C);
    source = command->data_0C;
    for (i = 0; i < battle_stage_state.entries_28[battle_stage_state.selected_20].count_0C; i++) {
        battle_stage_state.entries_28[battle_stage_state.selected_20].records_00[i] = source[i];
        battle_stage_state.entries_28[battle_stage_state.selected_20].records_00[i].resource_10 =
            battle_stage_state.entries_28[battle_stage_state.selected_20].resource_04;
        battle_stage_object_create((u8)i);
    }
}

static inline void fn_8000C19C_spawn(BattleStageRunCommandListCommand *command) {
    BattleStageRunCommandListObject *object;
    BattleStageRunCommandListSpawn *input;
    BattleStageRunCommandListInner *inner;

    input = command->data_0C;
    if (input->index_00 < battle_stage_state.entries_28[battle_stage_state.selected_20].count_0C) {
        object = task_set_task(task_layer4, battle_stage_task_kind_callback(4));
        arena_allocate_filled(&object->inner_24, 0x58, 0);
        inner = object->inner_24;
        inner->model_00 = ninja_tree_nth_node_preorder(
            battle_stage_state.entries_28[battle_stage_state.selected_20].records_00[input->index_00].model_00, input->key_02);
        arena_allocate_filled(&inner->payload_4C, 0x4C, 0);
        inner->payload_4C.spawn->block_0C = input->block_04;
        inner->payload_4C.spawn->marker_04 = -1;
    }
}

static inline void fn_8000C19C_pair(BattleStageRunCommandListCommand *command) {
    BattleStageRunCommandListObject *object;
    BattleStageRunCommandListPair *input;
    BattleStageRunCommandListInner *inner;

    input = command->data_0C;
    if (input->index_00 < battle_stage_state.entries_28[battle_stage_state.selected_20].count_0C) {
        object = task_set_task(task_layer4, battle_stage_task_kind_callback(5));
        arena_allocate_filled(&object->inner_24, 0x58, 0);
        inner = object->inner_24;
        inner->model_00 = ninja_tree_nth_node_preorder(
            battle_stage_state.entries_28[battle_stage_state.selected_20].records_00[input->index_00].model_00, input->key_02);
        arena_allocate_filled(&inner->payload_4C, 0x8, 0);
        inner->payload_4C.pair->first_04 = input->first_04;
        inner->payload_4C.pair->second_06 = input->second_06;
    }
}

static inline void fn_8000C19C_scalar(BattleStageRunCommandListCommand *command) {
    BattleStageRunCommandListObject *object;
    BattleStageRunCommandListFloatEntry *input;
    BattleStageRunCommandListInner *inner;

    input = command->data_0C;
    if (input->index_00 < battle_stage_state.entries_28[battle_stage_state.selected_20].count_0C) {
        object = task_set_task(task_layer4, battle_stage_task_kind_callback(7));
        arena_allocate_filled(&object->inner_24, 0x58, 0);
        inner = object->inner_24;
        arena_allocate_filled(&inner->payload_4C, 0xC, 0);
        inner->payload_4C.scalar->value_00 = input->value_04;
        inner->payload_4C.scalar->value_04 = input->value_08;
        inner->payload_4C.scalar->runtime_08 = battle_stage_state.entries_28[battle_stage_state.selected_20].runtime_08[input->index_00];
    }
}

static inline void fn_8000C19C_vector(BattleStageRunCommandListCommand *command) {
    BattleStageRunCommandListObject *object;
    BattleStageRunCommandListFloatPair *input;
    BattleStageRunCommandListInner *inner;

    input = command->data_0C;
    if (input->index_00 < battle_stage_state.entries_28[battle_stage_state.selected_20].count_0C) {
        object = task_set_task(task_layer4, battle_stage_task_kind_callback(8));
        arena_allocate_filled(&object->inner_24, 0x58, 0);
        inner = object->inner_24;
        arena_allocate_filled(&inner->payload_4C, 0x10, 0);
        inner->payload_4C.vector->first_00 = input->first_04;
        inner->payload_4C.vector->second_04 = input->second_08;
        inner->payload_4C.vector->third_08 = lbl_80348114;
        inner->payload_4C.vector->runtime_0C = battle_stage_state.entries_28[battle_stage_state.selected_20].runtime_08[input->index_00];
    }
}

static inline void fn_8000C19C_five(BattleStageRunCommandListCommand *command) {
    BattleStageRunCommandListObject *object;
    BattleStageRunCommandListFive *input;
    BattleStageRunCommandListInner *inner;

    input = command->data_0C;
    if (input->index_00 < battle_stage_state.entries_28[battle_stage_state.selected_20].count_0C) {
        object = task_set_task(task_layer4, battle_stage_task_kind_callback(9));
        arena_allocate_filled(&object->inner_24, 0x58, 0);
        inner = object->inner_24;
        inner->model_00 = ninja_tree_nth_node_preorder(
            battle_stage_state.entries_28[battle_stage_state.selected_20].records_00[input->index_00].model_00, input->key_02);
        arena_allocate_filled(&inner->payload_4C, 0x10, 0);
        inner->payload_4C.five->values_00[0] = input->values_04[0];
        inner->payload_4C.five->values_00[1] = input->values_04[1];
        inner->payload_4C.five->values_00[2] = input->values_04[2];
        inner->payload_4C.five->values_00[3] = input->values_04[3];
        inner->payload_4C.five->values_00[4] = input->values_04[4];
    }
}

static inline void fn_8000C19C_single(BattleStageRunCommandListCommand *command) {
    BattleStageRunCommandListObject *object;
    BattleStageRunCommandListShort *input;
    BattleStageRunCommandListInner *inner;

    input = command->data_0C;
    if (input->index_00 < battle_stage_state.entries_28[battle_stage_state.selected_20].count_0C) {
        object = task_set_task(task_layer4, battle_stage_task_kind_callback(10));
        arena_allocate_filled(&object->inner_24, 0x58, 0);
        inner = object->inner_24;
        arena_allocate_filled(&inner->payload_4C, 0x8, 0);
        inner->payload_4C.single->value_04 = input->value_08;
        inner->payload_4C.single->runtime_00 = battle_stage_state.entries_28[battle_stage_state.selected_20].runtime_08[input->index_00];
    }
}

void battle_stage_run_command_list(BattleStageRunCommandListCommand *command) {
    s16 kind;
    s16 group;

    for (;;) {
        kind = command->kind_00;
        group = command->group_02;
        if (kind < 0) {
            break;
        }
        switch ((group << 16) | kind) {
        case 0:
            fn_8000C19C_load(command);
            break;
        case 1:
            battle_stage_lights_start_list(command->data_0C);
            break;
        case 2:
            fn_8000C19C_spawn(command);
            break;
        case 3:
            fn_8000C19C_pair(command);
            break;
        case 4:
            battle_stage_rotation_create(command);
            break;
        case 6:
            fn_8000C19C_scalar(command);
            break;
        case 7:
            fn_8000C19C_vector(command);
            break;
        case 8:
            fn_8000C19C_five(command);
            break;
        case 9:
            fn_8000C19C_single(command);
            break;
        case 10:
            battle_stage_effect_create_kind_b(command);
            break;
        case 11:
            battle_stage_effect_create_kind_c(command);
            break;
        }
        command++;
    }
}
