typedef signed short s16;

typedef struct BattleCharacterHandlerBootstrapDrawBState {
    char pad_00[0x2];
    s16 field_02;
    char pad_04[0x0E];
    s16 state_12;
    char pad_14[0xD4];
    s16 field_E8;
} BattleCharacterHandlerBootstrapDrawBState;

typedef struct BattleCharacterHandlerBootstrapDrawBInner {
    char pad_00[0x4C];
    BattleCharacterHandlerBootstrapDrawBState *state_4C;
} BattleCharacterHandlerBootstrapDrawBInner;

typedef struct BattleCharacterHandlerBootstrapDrawBObject {
    char pad_00[0x24];
    BattleCharacterHandlerBootstrapDrawBInner *inner_24;
} BattleCharacterHandlerBootstrapDrawBObject;

typedef struct BattleCharacterHandlerBootstrapDrawBPayload {
    char pad_00[0x4];
    BattleCharacterHandlerBootstrapDrawBObject *object_04;
    BattleCharacterHandlerBootstrapDrawBObject *object_08;
    s16 field_0C;
    s16 field_0E;
} BattleCharacterHandlerBootstrapDrawBPayload;

typedef struct BattleCharacterHandlerBootstrapDrawBTask {
    char pad_00[0x24];
    BattleCharacterHandlerBootstrapDrawBPayload *payload_24;
} BattleCharacterHandlerBootstrapDrawBTask;

extern void *task_layer4;

extern void battle_character_motion_sequence_task(void);
extern BattleCharacterHandlerBootstrapDrawBTask *task_set_task(void *owner, void (*callback)(void));
extern int arena_allocate_filled(void * *out, int size, unsigned char value);
extern void battle_character_draw_and_advance(BattleCharacterHandlerBootstrapDrawBObject *object, s16 field_E8, int arg2,
                       int arg3, s16 field_02);

void battle_character_handler_bootstrap_draw_b(BattleCharacterHandlerBootstrapDrawBObject *object) {
    BattleCharacterHandlerBootstrapDrawBState *state = object->inner_24->state_4C;

    switch (state->state_12) {
    case 0: {
        BattleCharacterHandlerBootstrapDrawBTask *task;

        task = task_set_task(task_layer4, battle_character_motion_sequence_task);
        arena_allocate_filled((void * *)&task->payload_24, 0x18, 0);
        task->payload_24->object_04 = object;
        task->payload_24->object_08 = object;
        task->payload_24->field_0C = 0x0B;
        task->payload_24->field_0E = 0x04;
        state->state_12 = 1;
    }
    case 1:
        break;
    }

    battle_character_draw_and_advance(object, state->field_E8, 0, 0, state->field_02);
}
