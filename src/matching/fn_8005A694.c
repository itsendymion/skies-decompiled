typedef signed char s8;
typedef signed short s16;
typedef unsigned char u8;

typedef struct Fn8005A694ResourceEntry {
    u8 id;
    u8 pad_01[0x05];
    s16 flags;
    u8 pad_08[0x10];
    s16 index;
    s16 first;
    s16 second;
} Fn8005A694ResourceEntry;

typedef struct Fn8005A694ResourceState {
    u8 id;
    u8 pad_01[0x153];
    u8 *target_base;
} Fn8005A694ResourceState;

typedef struct Fn8005A694ResourceGroup {
    u8 pad_00[0x4C];
    Fn8005A694ResourceState *state;
} Fn8005A694ResourceGroup;

typedef struct Fn8005A694Context {
    u8 pad_00[0x24];
    Fn8005A694ResourceGroup *group;
} Fn8005A694Context;

typedef struct Fn8005A694Payload {
    s8 id;
    u8 pad_01[0x03];
    Fn8005A694Context *context;
    u8 *target;
    Fn8005A694ResourceEntry *entry;
} Fn8005A694Payload;

typedef struct Fn8005A694Task {
    u8 pad_00[0x18];
    u8 flags;
    u8 state;
    u8 pad_1A[0x0A];
    Fn8005A694Payload *payload;
} Fn8005A694Task;

typedef struct Fn8005A694Globals {
    u8 pad_00[0x1C4];
    int pending;
} Fn8005A694Globals;

extern Fn8005A694Globals battle_state;

extern int battle_character_exists(int value);
extern void battle_command_task_abort_check(Fn8005A694ResourceEntry *entry, u8 *state);
extern void chunk_edit_set_texture_flags_list(void *target, int mode);
extern void chunk_edit_first_drawable_chunk(void *target, void *payload, int mode);

void battle_command_node_colour_animation_task(Fn8005A694Task *task) {
    Fn8005A694Payload *payload = task->payload;

    switch (task->state) {
    case 0: {
        Fn8005A694Context *context = payload->context;
        Fn8005A694ResourceEntry *entry = payload->entry;
        Fn8005A694ResourceState *state = context->group->state;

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
