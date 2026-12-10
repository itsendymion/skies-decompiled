typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn8000C19CRecord {
    void *model_00;
    u8 pad_04[0xC];
    void *resource_10;
    u8 pad_14[0x38];
} Fn8000C19CRecord;

typedef struct Fn8000C19CResource {
    u8 pad_00[0x8];
    u32 *data_08;
} Fn8000C19CResource;

typedef struct Fn8000C19CEntry {
    Fn8000C19CRecord *records_00;
    Fn8000C19CResource *resource_04;
    void **runtime_08;
    u8 count_0C;
    u8 pad_0D[0x3];
    void *extra_10;
} Fn8000C19CEntry;

typedef struct Fn8000C19CState {
    u8 pad_00[0x20];
    s32 selected_20;
    u32 field_24;
    Fn8000C19CEntry *entries_28;
} Fn8000C19CState;

typedef struct Fn8000C19CCommand {
    s16 kind_00;
    s16 group_02;
    u8 pad_04[0x8];
    void *data_0C;
} Fn8000C19CCommand;

typedef struct Fn8000C19CBlock {
    u32 words[16];
} Fn8000C19CBlock;

typedef struct Fn8000C19CSpawn {
    s16 index_00;
    s16 key_02;
    Fn8000C19CBlock block_04;
} Fn8000C19CSpawn;

typedef struct Fn8000C19CPair {
    s16 index_00;
    s16 key_02;
    s16 first_04;
    s16 second_06;
} Fn8000C19CPair;

typedef struct Fn8000C19CFloatEntry {
    s16 index_00;
    s16 pad_02;
    f32 value_04;
    s16 value_08;
} Fn8000C19CFloatEntry;

typedef struct Fn8000C19CFloatPair {
    s16 index_00;
    s16 pad_02;
    f32 first_04;
    f32 second_08;
} Fn8000C19CFloatPair;

typedef struct Fn8000C19CFive {
    s16 index_00;
    s16 key_02;
    s16 values_04[5];
} Fn8000C19CFive;

typedef struct Fn8000C19CShort {
    s16 index_00;
    s16 pad_02[3];
    s16 value_08;
} Fn8000C19CShort;

typedef struct Fn8000C19CPayloadA {
    u8 pad_00[0x4];
    s16 marker_04;
    u8 pad_06[0x6];
    Fn8000C19CBlock block_0C;
} Fn8000C19CPayloadA;

typedef struct Fn8000C19CPayloadB {
    u8 pad_00[0x4];
    s16 first_04;
    s16 second_06;
} Fn8000C19CPayloadB;

typedef struct Fn8000C19CPayloadC {
    f32 value_00;
    s16 value_04;
    u8 pad_06[0x2];
    void *runtime_08;
} Fn8000C19CPayloadC;

typedef struct Fn8000C19CPayloadD {
    f32 first_00;
    f32 second_04;
    f32 third_08;
    void *runtime_0C;
} Fn8000C19CPayloadD;

typedef struct Fn8000C19CPayloadE {
    s16 values_00[5];
} Fn8000C19CPayloadE;

typedef struct Fn8000C19CPayloadF {
    void *runtime_00;
    s16 value_04;
} Fn8000C19CPayloadF;

typedef union Fn8000C19CPayload {
    Fn8000C19CPayloadA *spawn;
    Fn8000C19CPayloadB *pair;
    Fn8000C19CPayloadC *scalar;
    Fn8000C19CPayloadD *vector;
    Fn8000C19CPayloadE *five;
    Fn8000C19CPayloadF *single;
} Fn8000C19CPayload;

typedef struct Fn8000C19CInner {
    void *model_00;
    u8 pad_04[0x48];
    Fn8000C19CPayload payload_4C;
} Fn8000C19CInner;

typedef struct Fn8000C19CObject {
    u8 pad_00[0x24];
    Fn8000C19CInner *inner_24;
} Fn8000C19CObject;

extern Fn8000C19CState battle_stage_state;
extern void *task_layer4;
extern const f32 lbl_80348114;

extern void *arena_allocate_tracked(u32 size);
extern void battle_stage_object_create(u8 index);
extern void battle_stage_lights_start_list(void *data);
extern void *battle_stage_task_kind_callback(s32 kind);
extern Fn8000C19CObject *task_set_task(void *pool, void *resource);
extern void arena_allocate_filled(void *out, u32 size, s32 arg);
extern void *ninja_tree_nth_node_preorder(void *model, u16 key);
extern void battle_stage_rotation_create(Fn8000C19CCommand *command);
extern void battle_stage_effect_create_kind_b(Fn8000C19CCommand *command);
extern void battle_stage_effect_create_kind_c(Fn8000C19CCommand *command);

static inline void fn_8000C19C_load(Fn8000C19CCommand *command) {
    Fn8000C19CRecord *source;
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

static inline void fn_8000C19C_spawn(Fn8000C19CCommand *command) {
    Fn8000C19CObject *object;
    Fn8000C19CSpawn *input;
    Fn8000C19CInner *inner;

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

static inline void fn_8000C19C_pair(Fn8000C19CCommand *command) {
    Fn8000C19CObject *object;
    Fn8000C19CPair *input;
    Fn8000C19CInner *inner;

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

static inline void fn_8000C19C_scalar(Fn8000C19CCommand *command) {
    Fn8000C19CObject *object;
    Fn8000C19CFloatEntry *input;
    Fn8000C19CInner *inner;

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

static inline void fn_8000C19C_vector(Fn8000C19CCommand *command) {
    Fn8000C19CObject *object;
    Fn8000C19CFloatPair *input;
    Fn8000C19CInner *inner;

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

static inline void fn_8000C19C_five(Fn8000C19CCommand *command) {
    Fn8000C19CObject *object;
    Fn8000C19CFive *input;
    Fn8000C19CInner *inner;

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

static inline void fn_8000C19C_single(Fn8000C19CCommand *command) {
    Fn8000C19CObject *object;
    Fn8000C19CShort *input;
    Fn8000C19CInner *inner;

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

void battle_stage_run_command_list(Fn8000C19CCommand *command) {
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
