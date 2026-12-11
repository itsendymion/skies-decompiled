typedef signed short s16;

typedef struct BattleCharacterHandlerBootstrapDrawAState {
    char pad_00[0x2];
    s16 field_02;
    char pad_04[0x0E];
    s16 state_12;
    char pad_14[0xD4];
    s16 field_E8;
} BattleCharacterHandlerBootstrapDrawAState;

typedef struct BattleCharacterHandlerBootstrapDrawAInner {
    char pad_00[0x4C];
    BattleCharacterHandlerBootstrapDrawAState *state_4C;
} BattleCharacterHandlerBootstrapDrawAInner;

typedef struct BattleCharacterHandlerBootstrapDrawAObject {
    char pad_00[0x24];
    BattleCharacterHandlerBootstrapDrawAInner *inner_24;
} BattleCharacterHandlerBootstrapDrawAObject;

typedef struct BattleCharacterHandlerBootstrapDrawAPayload {
    char pad_00[0x4];
    BattleCharacterHandlerBootstrapDrawAObject *object_04;
    BattleCharacterHandlerBootstrapDrawAObject *object_08;
    s16 field_0C;
    s16 field_0E;
} BattleCharacterHandlerBootstrapDrawAPayload;

typedef struct BattleCharacterHandlerBootstrapDrawATask {
    char pad_00[0x24];
    BattleCharacterHandlerBootstrapDrawAPayload *payload_24;
} BattleCharacterHandlerBootstrapDrawATask;

extern void *task_layer4;

extern void battle_character_motion_sequence_task(void);
extern BattleCharacterHandlerBootstrapDrawATask *task_set_task(void *owner, void (*callback)(void));
extern int arena_allocate_filled(void *out, int size, unsigned char value);
extern void battle_character_draw_and_advance(BattleCharacterHandlerBootstrapDrawAObject *object, s16 field_E8, int arg2,
                        int arg3, s16 field_02);

void battle_character_handler_bootstrap_draw_a(BattleCharacterHandlerBootstrapDrawAObject *object) {
    BattleCharacterHandlerBootstrapDrawAState *state = object->inner_24->state_4C;

    switch (state->state_12) {
    case 0: {
        BattleCharacterHandlerBootstrapDrawATask *task;

        task = task_set_task(task_layer4, battle_character_motion_sequence_task);
        arena_allocate_filled(&task->payload_24, 0x18, 0);
        task->payload_24->object_04 = object;
        task->payload_24->object_08 = object;
        task->payload_24->field_0C = 0x0B;
        task->payload_24->field_0E = 0x05;
        state->state_12 = 1;
    }
    case 1:
        break;
    }

    battle_character_draw_and_advance(object, state->field_E8, 0, 0, state->field_02);
}
