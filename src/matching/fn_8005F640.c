typedef unsigned char u8;
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct BattleCommandCopyPoseAndTextureTaskState BattleCommandCopyPoseAndTextureTaskState;
typedef struct BattleCommandCopyPoseAndTextureTaskTable BattleCommandCopyPoseAndTextureTaskTable;
typedef struct BattleCommandCopyPoseAndTextureTaskContainer BattleCommandCopyPoseAndTextureTaskContainer;
typedef struct BattleCommandCopyPoseAndTextureTaskLink BattleCommandCopyPoseAndTextureTaskLink;
typedef struct BattleCommandCopyPoseAndTextureTaskOuter BattleCommandCopyPoseAndTextureTaskOuter;

typedef union BattleCommandCopyPoseAndTextureTaskActorId {
    s8 signed_value;
    u8 unsigned_value;
} BattleCommandCopyPoseAndTextureTaskActorId;

struct BattleCommandCopyPoseAndTextureTaskTable {
    BattleCommandCopyPoseAndTextureTaskActorId index_00;
    u8 pad_01[7];
    void *left_08;
    u8 pad_0C[0x38];
    u8 mode_44;
    u8 pad_45[0x10F];
    void *resource_154;
};

struct BattleCommandCopyPoseAndTextureTaskState {
    s16 counter_00;
    u8 mode_02;
    u8 pad_03;
    void *left_04;
    void *left_08;
    void *saved_0C;
    BattleCommandCopyPoseAndTextureTaskLink *outer_10;
    struct BattleCommandCopyPoseAndTextureTaskControl {
        s16 limit_00;
        u8 pad_02[4];
        s16 flags_06;
        void *left_08;
        u8 pad_0C[0x08];
        s16 limit_14;
    } *control_14;
};

struct BattleCommandCopyPoseAndTextureTaskContainer {
    void *left_00;
    u8 pad_04[4];
    void *left_08;
    u8 pad_0C[0x38];
    u8 mode_44;
    u8 pad_45[7];
    BattleCommandCopyPoseAndTextureTaskState *state_4C;
};

struct BattleCommandCopyPoseAndTextureTaskLink {
    u8 pad_00[0x24];
    struct BattleCommandCopyPoseAndTextureTaskTableContainer *node_24;
};

struct BattleCommandCopyPoseAndTextureTaskTableContainer {
    u8 pad_00[0x08];
    void *left_08;
    u8 pad_0C[0x38];
    u8 mode_44;
    u8 pad_45[7];
    BattleCommandCopyPoseAndTextureTaskTable *table_4C;
};

struct BattleCommandCopyPoseAndTextureTaskOuter {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    BattleCommandCopyPoseAndTextureTaskContainer *node_24;
};

typedef struct {
    u8 pad_00[0x1C4];
    s32 active_count_1C4;
    u8 pad_1C8[4];
    u32 flags_1CC;
} BattleCommandCopyPoseAndTextureTaskGlobals;

extern BattleCommandCopyPoseAndTextureTaskGlobals battle_state;
extern void *battle_debug_root;
extern u8 pad_inputs[];
extern int battle_slot_status_bits(u8 index, unsigned int mask);
extern int battle_character_is_acting(s32 value, BattleCommandCopyPoseAndTextureTaskLink *link);
extern void ninja_records_allocate_from_object(void *value, void *scratch);
extern void battle_character_swap_texture(void *value, int index);
extern void battle_ninja_trees_swap_models_with_scratch(void *left, void *right, s8 mode, void **scratch_out);
extern void arena_free_list0_clone(void *value);

void battle_command_copy_pose_and_texture_task(BattleCommandCopyPoseAndTextureTaskOuter *outer) {
    BattleCommandCopyPoseAndTextureTaskState *state;
    BattleCommandCopyPoseAndTextureTaskContainer *container;
    BattleCommandCopyPoseAndTextureTaskTable *table;
    struct BattleCommandCopyPoseAndTextureTaskTableContainer *node;

    container = outer->node_24;
    state = container->state_4C;
    node = state->outer_10->node_24;
    table = node->table_4C;

    switch (outer->state_19) {
    case 0:
        outer->state_19 = 1;
        /* fall through */
    case 1:
        if (state->counter_00 < state->control_14->limit_14) {
            break;
        }
        outer->state_19 = 2;
        container->mode_44 = 4;
        state->saved_0C = state->outer_10->node_24->left_08;
        state->mode_02 = state->outer_10->node_24->mode_44;
        ninja_records_allocate_from_object(container->left_00, &state->left_08);
        battle_ninja_trees_swap_models_with_scratch(state->left_08, table->resource_154, 0,
                    &state->left_04);
        state->outer_10->node_24->left_08 = container->left_08;
        state->outer_10->node_24->mode_44 = 4;
        /* fall through */
    case 2:
        if (battle_debug_root != 0) {
            if ((*(u32 *)(pad_inputs + 0x78) & 0x20) != 0) {
                outer->state_19 = 250;
            }
        } else if (battle_slot_status_bits(table->index_00.unsigned_value, 0x10) == 0) {
            outer->state_19 = 250;
        }
        break;
    case 3:
        if ((battle_state.flags_1CC & 0x40) == 0) {
            break;
        }
        outer->state_19 = 1;
        state->counter_00 = state->control_14->limit_14;
        break;

    case 250:
        node->left_08 = state->saved_0C;
        battle_character_swap_texture(state->outer_10, -1);
        state->outer_10->node_24->mode_44 = state->mode_02;
        battle_ninja_trees_swap_models_with_scratch(state->left_08, table->resource_154, 2,
                    &state->left_04);
        arena_free_list0_clone(state->left_04);
        arena_free_list0_clone(state->left_08);
        arena_free_list0_clone(state);
        outer->flags_18 |= 0x40;
        battle_state.active_count_1C4--;
        return;

    default:
        break;
    }

    state->counter_00++;
    if ((state->control_14->flags_06 & 0x2000) != 0) {
        switch (outer->state_19) {
        case 2:
            if (battle_character_is_acting(table->index_00.signed_value, state->outer_10) == 0) {
                break;
            }
            /* fall through */
        default:
            battle_state.flags_1CC |= 0x10;
            break;
        case 1:
            break;
        }

        if ((battle_state.flags_1CC & 0x80) != 0 &&
            (battle_state.flags_1CC & 0x40) == 0) {
            switch (outer->state_19) {
            case 1:
                outer->state_19 = 3;
                break;
            default:
                break;
            }
        }
    }

    return;
}
