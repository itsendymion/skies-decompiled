typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;
typedef signed short s16;
typedef float f32;

typedef struct BattleCutSweepCameraTaskRecordValue {
    u8 pad_00[4];
    s32 value_04;
} BattleCutSweepCameraTaskRecordValue;

typedef struct BattleCutSweepCameraTaskRecord {
    u8 pad_00[6];
    s16 value_06;
    u8 pad_08[0x54];
    BattleCutSweepCameraTaskRecordValue *value_5C;
} BattleCutSweepCameraTaskRecord;

typedef struct BattleCutSweepCameraTaskInner {
    u8 pad_00[0x4C];
    BattleCutSweepCameraTaskRecord *value_4C;
} BattleCutSweepCameraTaskInner;

typedef struct BattleCutSweepCameraTaskContext {
    u8 pad_00[0x24];
    BattleCutSweepCameraTaskInner *inner_24;
} BattleCutSweepCameraTaskContext;

typedef struct BattleCutSweepCameraTaskPayload {
    BattleCutSweepCameraTaskContext *context_00;
    f32 value_04;
    f32 value_08;
    s16 value_0C;
    s16 value_0E;
    s16 value_10;
    s16 value_12;
    s16 value_14;
} BattleCutSweepCameraTaskPayload;

typedef struct BattleCutSweepCameraTaskNode {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    BattleCutSweepCameraTaskPayload *payload_24;
} BattleCutSweepCameraTaskNode;

typedef struct BattleCutSweepCameraTaskSharedState {
    u8 pad_00[0x0C];
    f32 value_0C;
    u8 pad_10[8];
    f32 value_18;
    u8 pad_1C[4];
    f32 value_20;
    u8 pad_24[4];
    f32 value_28;
    u8 pad_2C[0x5C];
    s16 value_88;
    s16 value_8A;
    u16 value_8C;
} BattleCutSweepCameraTaskSharedState;

extern BattleCutSweepCameraTaskSharedState *battle_cut_record;
extern const f32 lbl_803488F0;
extern const f32 lbl_80348938;

void battle_cut_sweep_camera_task(BattleCutSweepCameraTaskNode *node)
{
    BattleCutSweepCameraTaskPayload *payload = node->payload_24;
    BattleCutSweepCameraTaskRecord *record = payload->context_00->inner_24->value_4C;

    switch (node->state_19) {
    case 0:
        node->state_19 = 1;
        battle_cut_record->value_88 = 1;
        battle_cut_record->value_8A = 0;
        battle_cut_record->value_8C = payload->value_0E;
        if (battle_cut_record->value_28 >= lbl_80348938) {
            payload->value_14 = 1;
            payload->value_08 = battle_cut_record->value_28 - lbl_80348938;
        } else {
            payload->value_14 = 2;
            payload->value_08 = battle_cut_record->value_28;
        }
        payload->value_04 = (battle_cut_record->value_18 + battle_cut_record->value_0C) /
            (f32)payload->value_0C;
        /* fall through */
    case 1:
        if (payload->value_14 != 0) {
            battle_cut_record->value_28 -= payload->value_08 / (f32)payload->value_0C;
            switch (payload->value_14) {
            case 2:
                if (battle_cut_record->value_28 <= 0.0f) {
                    battle_cut_record->value_28 = 0.0f;
                    payload->value_14 = 0;
                }
                break;
            case 1:
                if (battle_cut_record->value_28 <= 180.0f) {
                    battle_cut_record->value_28 = 180.0f;
                    payload->value_14 = 0;
                }
                break;
            }
        }
        battle_cut_record->value_20 -= payload->value_04;
        if (battle_cut_record->value_20 + battle_cut_record->value_0C <= lbl_803488F0) {
            battle_cut_record->value_20 = -battle_cut_record->value_0C;
            node->state_19 = 3;
            battle_cut_record->value_8A = payload->value_10;
            battle_cut_record->value_8C = record->value_5C->value_04;
        }
        break;
    case 2:
        if (record->value_06 != payload->value_12) {
            battle_cut_record->value_88 = 0;
            node->state_19 = 3;
        }
        break;
    case 3:
        node->state_19 = 4;
        break;
    case 4:
        node->flags_18 |= 0x40;
        break;
    }
}
