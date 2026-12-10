typedef unsigned char u8;
typedef unsigned int u32;
typedef signed short s16;
typedef signed int s32;
typedef float f32;

typedef struct Fn8004DB90Entry {
    f32 x;
    f32 y;
    f32 z;
} Fn8004DB90Entry;

typedef struct Fn8004DB90List {
    Fn8004DB90Entry *entries_00;
    u32 count_04;
} Fn8004DB90List;

typedef struct Fn8004DB90Target {
    u8 pad_000[0x1F4];
    Fn8004DB90List *list_1F4;
} Fn8004DB90Target;

typedef struct Fn8004DB90Owner {
    u8 pad_00[0x08];
    void *resource_08;
} Fn8004DB90Owner;

typedef struct Fn8004DB90Payload {
    u8 pad_00[0x08];
    Fn8004DB90List *list_08;
    u8 pad_0C[0x40];
    void *record_4C;
    void *resource_50;
    s32 marker_54;
} Fn8004DB90Payload;

typedef struct Fn8004DB90Object {
    u8 pad_00[0x24];
    Fn8004DB90Payload *payload_24;
} Fn8004DB90Object;

typedef struct Fn8004DB90Record {
    Fn8004DB90Object *object_00;
    Fn8004DB90Owner *owner_04;
} Fn8004DB90Record;

typedef struct Fn8004DB90Node {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    Fn8004DB90Payload *payload_24;
} Fn8004DB90Node;

typedef struct {
    u8 pad_00[0x1C4];
    s32 pending_1C4;
} Fn8004DB90Globals;

extern Fn8004DB90Globals battle_state;

extern void battle_mld_add_reference(void *resource);
extern void battle_mld_file_id_release(void *resource);
extern void arena_allocate_filled(void *slot, s32 size, s32 flags);
extern void *memcpy(void *destination, const void *source, u32 size);
extern void arena_free_list0_clone(void *record);
extern void battle_command_task_abort_check(void *owner, u8 *state);

void battle_effect_copy_texture_to_character(Fn8004DB90Node *node)
{
    Fn8004DB90Payload *source;
    Fn8004DB90Payload *payload;
    Fn8004DB90Record *record;
    Fn8004DB90Target *target;
    s16 i;

    payload = node->payload_24;
    record = payload->record_4C;
    source = record->object_00->payload_24;
    target = (Fn8004DB90Target *)source->record_4C;

    switch (node->state_19) {
    case 0:
        battle_mld_add_reference(record->owner_04->resource_08);
        node->state_19 = 1;
        node->payload_24->resource_50 = record->owner_04->resource_08;
        node->payload_24->marker_54 = -1;
        /* fall through */
    case 1:
        if (target->list_1F4 != 0) {
            node->state_19 = 250;
        } else {
            arena_allocate_filled(&target->list_1F4, sizeof(Fn8004DB90List), 0);
            *target->list_1F4 = *source->list_08;
            arena_allocate_filled(target->list_1F4, source->list_08->count_04 * sizeof(Fn8004DB90Entry), 0);
            memcpy(target->list_1F4->entries_00, source->list_08->entries_00, source->list_08->count_04 * sizeof(Fn8004DB90Entry));
            for (i = 0; (u32)i < source->list_08->count_04; i++) {
                target->list_1F4->entries_00[i] = *payload->list_08->entries_00;
            }
            node->state_19 = 2;
        }
        break;
    case 2:
        node->state_19 = 250;
        break;
    case 249:
    case 250:
        battle_mld_file_id_release(record->owner_04->resource_08);
        arena_free_list0_clone(record);
        node->flags_18 |= 0x40;
        battle_state.pending_1C4--;
        return;
    default:
        break;
    }

    battle_command_task_abort_check(record->owner_04, &node->state_19);
}
