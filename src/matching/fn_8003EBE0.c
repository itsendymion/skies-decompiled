typedef signed char s8;
typedef signed short s16;

typedef struct Fn8003EBE0Data {
    s8 selector_00;
    s8 variant_01;
    s16 first_02;
    s16 second_04;
    s16 value_06;
    s16 value_08;
    char pad_0A[6];
    s16 mode_10;
} Fn8003EBE0Data;

typedef struct Fn8003EBE0Payload {
    char pad_00[0x4C];
    Fn8003EBE0Data *data_4C;
} Fn8003EBE0Payload;

typedef struct Fn8003EBE0Task {
    char pad_00[0x24];
    Fn8003EBE0Payload *payload_24;
} Fn8003EBE0Task;

typedef struct Fn8003EBE0Node {
    char pad_00[0x24];
    s8 *index_24;
} Fn8003EBE0Node;

typedef struct Fn8003EBE0Slot {
    void *resource_00;
    s8 selector_04;
    s8 variant_05;
    s16 first_06;
    s16 second_08;
    char pad_0A[6];
} Fn8003EBE0Slot;

typedef struct Fn8003EBE0Global {
    char pad_00[0xCC];
    Fn8003EBE0Slot slots[2];
} Fn8003EBE0Global;

extern void *task_layer4;
extern Fn8003EBE0Global battle_state;

extern int battle_actor_route_available(s16 first, s16 second, void *task);
extern void battle_stream_wait_cached(void);
extern Fn8003EBE0Node *task_set_task(void *owner, void (*callback)(void));
extern void arena_allocate_filled(void *out, int size, int value);
extern void audio_stream_start_by_handle(void *resource);

void battle_stream_stop_actor(Fn8003EBE0Task *task) {
    Fn8003EBE0Payload *payload = task->payload_24;
    Fn8003EBE0Data *data = payload->data_4C;

    if (battle_actor_route_available(data->value_06, data->value_08, task) != 0 ||
        data->value_06 == 0x15 || data->value_06 == 0x16 ||
        data->mode_10 == 0x17 || data->mode_10 == 0x10) {
        s8 index = 0;

        while (index < 2) {
            if (battle_state.slots[index].selector_04 == data->selector_00 &&
                battle_state.slots[index].resource_00 != 0 &&
                battle_state.slots[index].variant_05 == 0) {
                Fn8003EBE0Node *node;

                audio_stream_start_by_handle(battle_state.slots[index].resource_00);
                node = task_set_task(task_layer4, battle_stream_wait_cached);
                arena_allocate_filled(&node->index_24, 1, 0);
                *node->index_24 = index;
                return;
            }

            index++;
        }
    }
}
