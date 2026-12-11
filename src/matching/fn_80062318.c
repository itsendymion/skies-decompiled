typedef unsigned char u8;
typedef signed short s16;
typedef unsigned int u32;
typedef float f32;

typedef struct BattleCutPublishModeTaskValue {
    u8 pad_00[4];
    u32 value_04;
} BattleCutPublishModeTaskValue;

typedef struct BattleCutPublishModeTaskResource {
    u8 pad_00[6];
    s16 value_06;
    u8 pad_08[0x54];
    BattleCutPublishModeTaskValue *value_5C;
    u8 pad_60[8];
    f32 value_68;
} BattleCutPublishModeTaskResource;

typedef struct BattleCutPublishModeTaskInner {
    u8 pad_00[0x4C];
    BattleCutPublishModeTaskResource *value_4C;
} BattleCutPublishModeTaskInner;

typedef struct BattleCutPublishModeTaskContext {
    u8 pad_00[0x24];
    BattleCutPublishModeTaskInner *inner_24;
} BattleCutPublishModeTaskContext;

typedef struct BattleCutPublishModeTaskPayload {
    BattleCutPublishModeTaskContext *context_00;
    s16 value_04;
    s16 value_06;
    s16 value_08;
    s16 value_0A;
} BattleCutPublishModeTaskPayload;

typedef struct BattleCutPublishModeTaskTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    BattleCutPublishModeTaskPayload *payload_24;
} BattleCutPublishModeTaskTask;

typedef struct BattleCutPublishModeTaskSharedState {
    u8 pad_00[0x88];
    s16 value_88;
    s16 value_8A;
    s16 value_8C;
} BattleCutPublishModeTaskSharedState;

extern BattleCutPublishModeTaskSharedState *battle_cut_record;
extern f32 lbl_803488E8;

void battle_cut_publish_mode_task(BattleCutPublishModeTaskTask *task)
{
    BattleCutPublishModeTaskPayload *payload = task->payload_24;
    BattleCutPublishModeTaskResource *resource = payload->context_00->inner_24->value_4C;

    if (task->state_19 != 3 && resource->value_06 != payload->value_04) {
        task->state_19 = 2;
    }

    switch (task->state_19) {
    case 0:
        task->state_19 = 1;
        battle_cut_record->value_88 = payload->value_06;
        battle_cut_record->value_8A = payload->value_08;
        battle_cut_record->value_8C = payload->value_0A;

        switch (payload->value_06) {
        case 2:
            resource->value_68 = (f32)resource->value_5C->value_04 - lbl_803488E8;
            break;
        case 3:
            resource->value_68 = (f32)payload->value_08;
            break;
        }
        break;
    case 2:
        battle_cut_record->value_88 = 0;
        task->state_19 = 3;
        break;
    case 3:
        task->flags_18 |= 0x40;
        break;
    }
}
