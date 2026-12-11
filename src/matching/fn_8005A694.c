typedef signed char s8;
typedef signed short s16;
typedef unsigned char u8;

typedef struct BattleCommandNodeColourAnimationTaskResourceEntry {
    u8 id;
    u8 pad_01[0x05];
    s16 flags;
    u8 pad_08[0x10];
    s16 index;
    s16 first;
    s16 second;
} BattleCommandNodeColourAnimationTaskResourceEntry;

typedef struct BattleCommandNodeColourAnimationTaskResourceState {
    u8 id;
    u8 pad_01[0x153];
    u8 *target_base;
} BattleCommandNodeColourAnimationTaskResourceState;

typedef struct BattleCommandNodeColourAnimationTaskResourceGroup {
    u8 pad_00[0x4C];
    BattleCommandNodeColourAnimationTaskResourceState *state;
} BattleCommandNodeColourAnimationTaskResourceGroup;

typedef struct BattleCommandNodeColourAnimationTaskContext {
    u8 pad_00[0x24];
    BattleCommandNodeColourAnimationTaskResourceGroup *group;
} BattleCommandNodeColourAnimationTaskContext;

typedef struct BattleCommandNodeColourAnimationTaskPayload {
    s8 id;
    u8 pad_01[0x03];
    BattleCommandNodeColourAnimationTaskContext *context;
    u8 *target;
    BattleCommandNodeColourAnimationTaskResourceEntry *entry;
} BattleCommandNodeColourAnimationTaskPayload;

typedef struct BattleCommandNodeColourAnimationTaskTask {
    u8 pad_00[0x18];
    u8 flags;
    u8 state;
    u8 pad_1A[0x0A];
    BattleCommandNodeColourAnimationTaskPayload *payload;
} BattleCommandNodeColourAnimationTaskTask;

typedef struct BattleCommandNodeColourAnimationTaskGlobals {
    u8 pad_00[0x1C4];
    int pending;
} BattleCommandNodeColourAnimationTaskGlobals;

extern BattleCommandNodeColourAnimationTaskGlobals battle_state;

extern int battle_character_exists(int value);
extern void battle_command_task_abort_check(BattleCommandNodeColourAnimationTaskResourceEntry *entry, u8 *state);
extern void chunk_edit_set_texture_flags_list(void *target, int mode);
extern void chunk_edit_first_drawable_chunk(void *target, void *payload, int mode);

void battle_command_node_colour_animation_task(BattleCommandNodeColourAnimationTaskTask *task) {
    BattleCommandNodeColourAnimationTaskPayload *payload = task->payload;

    switch (task->state) {
    case 0: {
        BattleCommandNodeColourAnimationTaskContext *context = payload->context;
        BattleCommandNodeColourAnimationTaskResourceEntry *entry = payload->entry;
        BattleCommandNodeColourAnimationTaskResourceState *state = context->group->state;

        payload->target = state->target_base + entry->index * 0x34;
        chunk_edit_set_texture_flags_list(payload->target, 0);
        payload->id = state->id;
        task->state = 1;
    }
    case 1: {
        s16 params[2];

        if (battle_character_exists(payload->id) == 0) {
            task->state = 0xFA;
            break;
        }

        params[0] = payload->entry->first;
        params[1] = payload->entry->second;
        chunk_edit_first_drawable_chunk(payload->target, params, 0);
        break;
    }
    case 0xF9:
    case 0xFA:
        task->flags |= 0x40;
        battle_state.pending -= 1;
        return;
    default:
        break;
    }

    battle_command_task_abort_check(payload->entry, &task->state);
}
