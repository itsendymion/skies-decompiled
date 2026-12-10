typedef unsigned char u8;
typedef unsigned int u32;
typedef signed short s16;
typedef signed int s32;

typedef struct Fn80037918Inner {
    u8 kind_00;
    u8 pad_01[5];
    s16 mode_06;
    s16 phase_08;
    u8 pad_0A[0x132];
    u8 first_13C[0xC];
    u8 second_148[0xC];
} Fn80037918Inner;

typedef struct Fn80037918State {
    u8 pad_00[0x4C];
    Fn80037918Inner *inner_4C;
} Fn80037918State;

typedef struct Fn80037918Object {
    u8 pad_00[0x24];
    Fn80037918State *state_24;
} Fn80037918Object;

typedef struct Fn80037918Payload {
    u8 pad_00[8];
    Fn80037918Object *owner_08;
} Fn80037918Payload;

typedef struct Fn80037918Task {
    u8 pad_00[0x24];
    Fn80037918Payload *payload_24;
} Fn80037918Task;

typedef struct Fn80037918Header {
    u32 words_00[0x19];
} Fn80037918Header;

typedef struct Fn80037918Save {
    Fn80037918Header header_00;
    u8 first_64[12][0xC];
    u8 second_F4[12][0xC];
} Fn80037918Save;

typedef struct Fn80037918Global {
    u8 pad_00[0x1C8];
    s16 field_1C8;
    u8 pad_1CA[2];
    u32 flags_1CC;
} Fn80037918Global;

extern Fn80037918Object *battle_character_tasks[12];
extern Fn80037918Global battle_state;
extern void *task_layer4;
extern Fn80037918Save *battle_workspace_snapshot;

extern s32 battle_slot_status_bits(u8 kind, u32 mask);
extern Fn80037918Task *task_set_task(void *pool, void (*callback)(void));
extern void battle_field_transition_task(void);
extern void arena_allocate_filled(void *slot, u32 size, s32 mode);
extern void arena_free_list0_clone(void *resource);
extern Fn80037918Header *battle_descriptor_registry_entry(s16 index);
extern void battle_vector_copy(void *destination, void *source);
extern void battle_vector_copy_words(void *destination, void *source);

/* Reloads every character's saved blocks from the new save image; inlined
 * here as in retail (the helper keeps the retail cursor/offset colouring and
 * the offset register copied from the loop index). */
static inline void restore_all(void)
{
    s16 i;
    Fn80037918Inner *inner;

    for (i = 0; i < 12; i++) {
        if (battle_character_tasks[i] != 0) {
            inner = battle_character_tasks[i]->state_24->inner_4C;
            battle_vector_copy(inner->first_13C, battle_workspace_snapshot->first_64[i]);
            battle_vector_copy_words(inner->second_148, battle_workspace_snapshot->second_F4[i]);
        }
    }
}

/* Shared reset of the field-state word and its four high flags. */
static inline void clear_flags(void)
{
    battle_state.field_1C8 = 0;
    battle_state.flags_1CC &= ~0x80;
    battle_state.flags_1CC &= ~0x40;
    battle_state.flags_1CC &= ~0x20;
    battle_state.flags_1CC &= ~0x10;
}

void battle_field_transition_start(Fn80037918Object *object)
{
    Fn80037918Inner *inner;
    Fn80037918Task *task;

    inner = object->state_24->inner_4C;
    if (battle_slot_status_bits(inner->kind_00, 0x400000) != 0) {
        clear_flags();
    } else if (inner->mode_06 == 0x18) {
        switch (inner->phase_08) {
        case 0x24:
        case 0x25:
        case 0x26:
        case 0x27:
        case 0x28:
        case 0x29:
        case 0x2A:
        case 0x2B:
        case 0x2C:
        case 0x2D:
        case 0x2E:
        case 0x2F:
        case 0x30:
        case 0x31:
        case 0x32:
        case 0x33:
        case 0x34:
        case 0x35:
        case 0x36:
        case 0x37:
        case 0x38:
        case 0x39:
        case 0x3A:
        case 0x3B:
            clear_flags();
            task = task_set_task(task_layer4, battle_field_transition_task);
            arena_allocate_filled(&task->payload_24, 0xC, 0);
            task->payload_24->owner_08 = object;
            if (battle_workspace_snapshot != 0) {
                arena_free_list0_clone(battle_workspace_snapshot);
            }
            arena_allocate_filled(&battle_workspace_snapshot, 0x184, 0);
            battle_workspace_snapshot->header_00 = *battle_descriptor_registry_entry(0);
            restore_all();
            break;
        }
    }
}
