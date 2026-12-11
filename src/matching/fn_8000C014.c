typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct BattleStageRotationCreateInput {
    s16 index;
    s16 pad_02;
    u32 value_04;
    f32 axes[3];
} BattleStageRotationCreateInput;

typedef struct BattleStageRotationCreateEntry {
    char pad0[8];
    u32 *value_8;
    u8 limit;
    char padD[3];
    u32 value_10;
} BattleStageRotationCreateEntry;

typedef struct BattleStageRotationCreateState {
    char pad0[0x20];
    int selected;
    char pad24[4];
    BattleStageRotationCreateEntry *entries;
} BattleStageRotationCreateState;

typedef struct BattleStageRotationCreatePayload {
    s32 rates[3];
    u32 value_0C;
    f32 axes[3];
    u32 value_1C;
} BattleStageRotationCreatePayload;

typedef struct BattleStageRotationCreateInner {
    char pad0[0x4C];
    BattleStageRotationCreatePayload *payload;
} BattleStageRotationCreateInner;

typedef struct BattleStageRotationCreateObject {
    char pad0[0x24];
    BattleStageRotationCreateInner *inner;
} BattleStageRotationCreateObject;

typedef struct BattleStageRotationCreateOuter {
    char pad0[0xC];
    BattleStageRotationCreateInput *input;
} BattleStageRotationCreateOuter;

extern BattleStageRotationCreateState battle_stage_state;
extern void *task_layer4;
extern const f32 lbl_80348114;
extern const f32 lbl_80348128;
extern const f32 lbl_8034812C;
extern const f32 lbl_80348130;
extern void *battle_stage_task_kind_callback(int arg0);
extern BattleStageRotationCreateObject *task_set_task(void *arg0, void *arg1);
extern void arena_allocate_filled(void *out, u32 size, int arg2);

void battle_stage_rotation_create(BattleStageRotationCreateOuter *arg0) {
    BattleStageRotationCreateInput *input = arg0->input;
    BattleStageRotationCreateState *state = &battle_stage_state;

    if (input->index < state->entries[state->selected].limit) {
        BattleStageRotationCreateObject *object = task_set_task(task_layer4, battle_stage_task_kind_callback(6));
        BattleStageRotationCreateInner *inner;
        BattleStageRotationCreatePayload *payload;
        s32 i;
        arena_allocate_filled(&object->inner, 0x58, 0);
        inner = object->inner;
        arena_allocate_filled(&inner->payload, 0x20, 0);
        payload = inner->payload;
        payload->value_0C = input->value_04;
        for (i = 0; i < 3; i++) {
            payload->axes[i] = input->axes[i];
            if (lbl_80348114 == input->axes[i]) {
                payload->rates[i] = 0;
            } else {
                payload->rates[i] = (s32)(lbl_80348128 * (lbl_8034812C / (lbl_80348130 * input->axes[i])));
            }
        }
        payload->value_1C = state->entries[state->selected].value_8[input->index];
    }
}
