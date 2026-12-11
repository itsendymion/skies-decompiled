typedef signed short s16;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleStageEffectCreateKindCInput {
    s16 index;
    s16 field_02;
    s16 field_04;
    s16 field_06;
    float x;
    float y;
    float z;
    char pad_14[0xC];
    s16 field_20;
    s16 field_22;
    s16 field_24;
} BattleStageEffectCreateKindCInput;

typedef struct BattleStageEffectCreateKindCEntry {
    char pad0[8];
    u32 *value_8;
    u8 limit;
    char padD[3];
    u32 value_10;
} BattleStageEffectCreateKindCEntry;

typedef struct BattleStageEffectCreateKindCState {
    char pad0[0x20];
    int selected;
    char pad24[4];
    BattleStageEffectCreateKindCEntry *entries;
} BattleStageEffectCreateKindCState;

typedef struct BattleStageEffectCreateKindCPayload {
    u32 value_0;
    u32 value_4;
    s16 field_08;
    s16 field_0A;
    float x;
    float y;
    float z;
    char pad_18[0xC];
    s16 field_24;
    s16 field_26;
    s16 field_28;
} BattleStageEffectCreateKindCPayload;

typedef struct BattleStageEffectCreateKindCInner {
    char pad0[0x4C];
    BattleStageEffectCreateKindCPayload *payload;
} BattleStageEffectCreateKindCInner;

typedef struct BattleStageEffectCreateKindCObject {
    char pad0[0x24];
    BattleStageEffectCreateKindCInner *inner;
} BattleStageEffectCreateKindCObject;

typedef struct BattleStageEffectCreateKindCOuter {
    char pad0[0xC];
    BattleStageEffectCreateKindCInput *input;
} BattleStageEffectCreateKindCOuter;

extern BattleStageEffectCreateKindCState battle_stage_state;
extern void *task_layer4;
extern void *battle_stage_task_kind_callback(int arg0);
extern BattleStageEffectCreateKindCObject *task_set_task(void *arg0, void *arg1);
extern void arena_allocate_filled(void *out, u32 size, int arg2);

void battle_stage_effect_create_kind_c(BattleStageEffectCreateKindCOuter *arg0) {
    BattleStageEffectCreateKindCInput *input = arg0->input;
    BattleStageEffectCreateKindCState *state = &battle_stage_state;

    if (input->index < state->entries[state->selected].limit && input->field_20 != 0) {
        BattleStageEffectCreateKindCObject *object = task_set_task(task_layer4, battle_stage_task_kind_callback(0xC));
        BattleStageEffectCreateKindCInner *inner;
        BattleStageEffectCreateKindCPayload *payload;

        arena_allocate_filled(&object->inner, 0x58, 0);
        inner = object->inner;
        arena_allocate_filled(&inner->payload, 0x50, 0);
        payload = inner->payload;

        payload->field_26 = input->field_22;
        payload->field_08 = input->field_04;
        payload->field_24 = input->field_20;
        payload->field_0A = input->field_06;
        payload->field_28 = input->field_24;
        payload->x = input->x;
        payload->y = input->y;
        payload->z = input->z;
        payload->value_0 = *state->entries[state->selected].value_8;
        payload->value_4 = state->entries[state->selected].value_10;
    }
}
