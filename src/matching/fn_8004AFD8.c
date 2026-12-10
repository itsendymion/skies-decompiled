typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;
typedef float f32;
typedef double f64;

typedef struct Fn8004AFD8State Fn8004AFD8State;
typedef struct Fn8004AFD8Middle Fn8004AFD8Middle;
typedef struct Fn8004AFD8Entry Fn8004AFD8Entry;
typedef struct Fn8004AFD8Payload Fn8004AFD8Payload;
typedef struct Fn8004AFD8Node Fn8004AFD8Node;
typedef struct Fn8004AFD8Params Fn8004AFD8Params;

typedef struct Fn8004AFD8Head {
    u32 word_00;
    u32 word_04;
    u32 word_08;
    u32 word_0C;
    u32 mode_10;
} Fn8004AFD8Head;

struct Fn8004AFD8Params {
    Fn8004AFD8Head head;
    f32 extra_14[3];
    f32 value_20;
    /* Retail copies these twelve unwritten trailing bytes with the record. */
    u8 trailing_24[12];
};

struct Fn8004AFD8State {
    u8 pad_00[0x02];
    s16 field_02;
    s16 kind_04;
    u8 pad_06[0x02];
    u32 flags_04_unused;
    u8 *data_0C;
    u8 *copy_10;
    u32 handle_14;
    Fn8004AFD8Params params_18;
};

typedef struct Fn8004AFD8Source {
    u32 pad_00;
    u32 flags_04;
    u8 *data_08;
    u8 *data_0C;
    f32 value_10;
    u8 pad_14[0x04];
    Fn8004AFD8Head head_18;
    u8 pad_2C[0x04];
    f32 extra_30[3];
} Fn8004AFD8Source;

typedef struct Fn8004AFD8Header {
    u8 pad_00[0x10];
    u8 *table_10;
    u8 pad_14[0x4C - 0x14];
} Fn8004AFD8Header;

struct Fn8004AFD8Middle {
    Fn8004AFD8Header header;
    Fn8004AFD8Source *source_4C;
};

struct Fn8004AFD8Entry {
    u8 pad_00[0x24];
    Fn8004AFD8Middle *middle_24;
};

typedef struct Fn8004AFD8NewMiddle {
    Fn8004AFD8Header header;
    Fn8004AFD8State *state_4C;
} Fn8004AFD8NewMiddle;

struct Fn8004AFD8Payload {
    u16 count_00;
    u8 pad_02[2];
    void *arg_04;
    Fn8004AFD8Entry *entry_08;
    f32 delta_0C;
    f32 delta_10;
    u8 pad_14[0x10];
    s16 spawn_start_24;
    s16 spawn_end_26;
    s16 spawn_interval_28;
    s16 spawn_kind_2A;
    s16 event_2C;
    s16 event_2E;
    s16 start_30;
    s16 duration_30;
    s16 start_34;
    s16 duration_34;
    s16 arg_38;
};

struct Fn8004AFD8Node {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0xA];
    Fn8004AFD8Payload *payload_24;
};

typedef struct Fn8004AFD8NewNode {
    u8 pad_00[0x24];
    Fn8004AFD8NewMiddle *middle_24;
} Fn8004AFD8NewNode;

typedef struct {
    u8 pad_00[0x1C4];
    u32 active_count_1C4;
} Fn8004AFD8Globals;

extern f32 lbl_80348698;
extern f32 lbl_8034869C;
extern f32 lbl_803486A0;
extern f64 lbl_803486A8;
extern Fn8004AFD8Globals battle_state;
extern int battle_character_attachment_task(void *arg0, Fn8004AFD8Entry **out, s16 arg2);
extern void battle_command_task_abort_check(void *object, u8 *state);
extern void battle_vector_copy(f32 *source, f32 *dest);
extern Fn8004AFD8NewNode *battle_task_node_create_counted(void (*callback)(void));
extern void arena_allocate_filled(void *slot, s32 size, s32 flags);
extern void *arena_allocate_tracked(s32 size);
extern void *memcpy(void *dst, const void *src, u32 size);
extern void battle_parse_save_command_name(void *table, u32 *out);
extern void battle_motion_matrix_suspend_or_resume(void *data);
extern void battle_trail_copy_task(void);

/* Matching-only literal ordering for the shared retail pool at 80348698.
 * The production function selector discards these helpers and this duplicate
 * pool, retaining the target body and references to the existing constants.
 */
f32 order_minus_one(void) { return -1.0f; }
f32 order_one(void) { return 1.0f; }
f32 order_zero(void) { return 0.0f; }
f32 order_byte_max(void) { return 255.0f; }

static inline void SpawnNode(Fn8004AFD8Payload *payload, Fn8004AFD8Entry *entry, Fn8004AFD8Source *source)
{
    Fn8004AFD8Params params;
    u32 handle;
    u8 *data_0C;
    u8 *data_08;
    Fn8004AFD8NewNode *spawned;
    Fn8004AFD8NewMiddle *middle;
    Fn8004AFD8State *state;
    s16 kind;

    kind = payload->spawn_kind_2A;
    params.head = source->head_18;
    params.head.mode_10 &= 0xFFFFFFF0;
    params.head.mode_10 |= 2;
    battle_vector_copy(source->extra_30, params.extra_14);
    params.value_20 = source->value_10;
    data_0C = source->data_0C;
    data_08 = source->data_08;

    spawned = battle_task_node_create_counted(battle_trail_copy_task);
    arena_allocate_filled(&spawned->middle_24, 0x58, 0);
    middle = spawned->middle_24;
    middle->header = entry->middle_24->header;
    arena_allocate_filled(&middle->state_4C, 0x48, 0);
    state = middle->state_4C;
    state->params_18 = params;
    state->data_0C = data_08;
    if (data_0C != 0) {
        state->copy_10 = arena_allocate_tracked(0x40);
        memcpy(state->copy_10, data_0C, 0x40);
    }
    state->field_02 = 0;
    state->kind_04 = kind;
    battle_parse_save_command_name(middle->header.table_10 + 0xC, &handle);
    state->handle_14 = handle;
}

void battle_weapon_effect_controller_task(Fn8004AFD8Node *node) {
    Fn8004AFD8Payload *payload = node->payload_24;
    s16 duration;
    s32 count;
    s32 first_event;
    Fn8004AFD8Source *source;
    Fn8004AFD8Entry *entry;

    switch (node->state_19) {
    case 0:
        if (battle_character_attachment_task(payload->arg_04, &payload->entry_08, payload->arg_38) != 0) {
            node->state_19 = 1;
            source = payload->entry_08->middle_24->source_4C;
            source->flags_04 |= 0x08000000u;
        } else {
            node->state_19 = 250;
            break;
        }
        /* fall through */
    case 1:
        entry = payload->entry_08;
        source = entry->middle_24->source_4C;

        if (payload->count_00 >= payload->spawn_start_24 &&
            payload->count_00 < payload->spawn_end_26 &&
            payload->spawn_start_24 != payload->spawn_end_26 &&
            payload->count_00 % payload->spawn_interval_28 == 0) {
            SpawnNode(payload, entry, source);
        }

        if (payload->count_00 >= payload->start_34) {
            duration = payload->duration_34;

            if (duration != 0) {
                if (payload->count_00 == payload->start_34 &&
                    source->value_10 < lbl_803486A0) {
                    payload->delta_0C =
                        source->value_10 / (f32)duration * lbl_80348698;
                }
                if (payload->count_00 <
                    payload->start_34 + payload->duration_34) {
                    source->value_10 += payload->delta_0C;
                    if (source->value_10 > 0.0f) {
                        source->value_10 = 0.0f;
                    }
                }
            }
        }

        if (payload->count_00 >= payload->start_30) {
            duration = payload->duration_30;

            if (duration != 0) {
                if (payload->count_00 == payload->start_30 &&
                    source->value_10 > lbl_80348698) {
                    payload->delta_10 =
                        (lbl_8034869C + source->value_10) /
                        (f32)duration * lbl_80348698;
                }
                if (payload->count_00 <
                    payload->start_30 + payload->duration_30) {
                    source->value_10 += payload->delta_10;
                    if (source->value_10 <= -1.0f) {
                        source->value_10 = -1.0f;
                    }
                }
            }
        }

        count = payload->count_00;
        first_event = payload->event_2C;
        if ((count == first_event || count == payload->event_2E) &&
            first_event != payload->event_2E) {
            battle_motion_matrix_suspend_or_resume(source->data_0C);
        }

        if (payload->count_00 >= payload->spawn_end_26 &&
            payload->count_00 >= payload->event_2E &&
            payload->count_00 >= payload->start_34 + payload->duration_34 &&
            payload->count_00 >= payload->start_30 + payload->duration_30) {
            node->state_19 = 250;
        }
        break;

    case 249:
        payload->entry_08->middle_24->source_4C->value_10 = lbl_803486A0;
        /* fall through */
    case 250:
        payload->entry_08->middle_24->source_4C->flags_04 &= ~0x08000000u;
        node->flags_18 |= 0x40;
        battle_state.active_count_1C4--;
        return;

    default:
        break;
    }

    payload->count_00++;
    battle_command_task_abort_check((u8 *)payload + 0x14, &node->state_19);
}
