typedef signed short s16;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Fn8000BF48Input {
    s16 index;
    char pad2[0x2];
    u32 value_4;
    float x;
    float y;
    float z;
    s16 count;
} Fn8000BF48Input;

typedef struct Fn8000BF48Entry {
    char pad0[0xC];
    u8 limit;
    char padD[0x7];
} Fn8000BF48Entry;

typedef struct Fn8000BF48State {
    char pad0[0x20];
    int selected;
    char pad24[0x4];
    Fn8000BF48Entry* entries;
} Fn8000BF48State;

typedef struct Fn8000BF48Payload {
    char pad0[0x8];
    u32 value_8;
    float x;
    float y;
    float z;
    s16 count;
} Fn8000BF48Payload;

typedef struct Fn8000BF48Inner {
    char pad0[0x4C];
    Fn8000BF48Payload* payload;
} Fn8000BF48Inner;

typedef struct Fn8000BF48Object {
    char pad0[0x24];
    Fn8000BF48Inner* inner;
} Fn8000BF48Object;

typedef struct Fn8000BF48Outer {
    char pad0[0xC];
    Fn8000BF48Input* input;
} Fn8000BF48Outer;

extern Fn8000BF48State battle_stage_state;
extern void* task_layer4;

extern void* battle_stage_task_kind_callback(int arg0);
extern Fn8000BF48Object* task_set_task(void* arg0, void* arg1);
extern void arena_allocate_filled(void* out, u32 size, int arg2);

/* Spawns a kind-0xB effect task from a command when its index is below
   the selected entry's limit and its count is nonzero. Copies position,
   value and count into the task payload. */
void battle_stage_effect_create_kind_b(Fn8000BF48Outer* arg0) {
    Fn8000BF48Input* input = arg0->input;
    Fn8000BF48State* state = &battle_stage_state;

    if (input->index < state->entries[state->selected].limit && input->count != 0) {
        Fn8000BF48Object* object = task_set_task(task_layer4, battle_stage_task_kind_callback(0xB));
        Fn8000BF48Inner* inner;
        Fn8000BF48Payload* payload;

        arena_allocate_filled(&object->inner, 0x58, 0);
        inner = object->inner;
        arena_allocate_filled(&inner->payload, 0x38, 0);
        payload = inner->payload;

        payload->x = input->x;
        payload->y = input->y;
        payload->z = input->z;
        payload->value_8 = input->value_4;
        payload->count = input->count;
    }
}
