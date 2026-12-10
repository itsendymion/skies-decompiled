typedef signed short s16;

typedef struct Fn80018084State {
    char pad0[0x2];
    s16 field_02;
    char pad04[0xe];
    s16 state_12;
    char pad14[0xd4];
    s16 field_e8;
} Fn80018084State;

typedef struct Fn80018084Inner {
    char pad0[0x4c];
    Fn80018084State *state;
} Fn80018084Inner;

typedef struct Fn80018084Object {
    char pad0[0x24];
    Fn80018084Inner *inner;
} Fn80018084Object;

typedef struct Fn80018084Payload {
    char pad0[0x4];
    Fn80018084Object *object_04;
    Fn80018084Object *object_08;
    s16 field_0c;
    s16 field_0e;
    s16 field_10;
    s16 field_12;
    s16 field_14;
    s16 field_16;
} Fn80018084Payload;

typedef struct Fn80018084Task {
    char pad0[0x24];
    Fn80018084Payload *payload;
} Fn80018084Task;

extern void *task_layer4;

extern void battle_actor_turn_toward_target(Fn80018084Object *object);
extern void battle_character_motion_sequence_task(void);
extern Fn80018084Task *task_set_task(void *owner, void (*callback)(void));
extern int arena_allocate_filled(void **out, int size, unsigned char value);
extern void battle_character_draw_and_advance(Fn80018084Object *object, s16 field_e8, int arg2,
                       int arg3, s16 field_02);

void battle_character_handler_start_motion_task(Fn80018084Object *object) {
    Fn80018084State *state = object->inner->state;

    switch (state->state_12) {
    case 0: {
        Fn80018084Task *task;

        battle_actor_turn_toward_target(object);
        task = task_set_task(task_layer4, battle_character_motion_sequence_task);
        arena_allocate_filled((void **)&task->payload, 0x18, 0);
        task->payload->object_04 = object;
        task->payload->object_08 = object;
        task->payload->field_0c = 0x1e;
        task->payload->field_12 = 2;
        task->payload->field_0e = 0x1e;
        task->payload->field_14 = 3;
        task->payload->field_10 = 0x1e;
        task->payload->field_16 = 4;
        state->state_12 = 1;
    }
    case 1:
        break;
    }

    battle_character_draw_and_advance(object, state->field_e8, 0, 0, state->field_02);
}
