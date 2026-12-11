typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct BattleCutCameraSyncYawVec3f {
    f32 x;
    f32 y;
    f32 z;
} BattleCutCameraSyncYawVec3f;

typedef struct BattleCutCameraSyncYawAction {
    u8 pad_00[0x06];
    s16 kind_06;
} BattleCutCameraSyncYawAction;

typedef struct BattleCutCameraSyncYawPayload {
    u8 pad_00[0x2C];
    s32 angle_2C;
    u8 pad_30[0x1C];
    BattleCutCameraSyncYawAction *action_4C;
} BattleCutCameraSyncYawPayload;

typedef struct BattleCutCameraSyncYawNode {
    u8 pad_00[0x24];
    BattleCutCameraSyncYawPayload *payload_24;
} BattleCutCameraSyncYawNode;

typedef struct BattleCutCameraSyncYawSharedState {
    u8 pad_00[0x08];
    BattleCutCameraSyncYawVec3f rotation_08;
    u8 pad_14[0x0C];
    f32 value_20;
    BattleCutCameraSyncYawVec3f target_24;
    u8 pad_30[0x0C];
    BattleCutCameraSyncYawVec3f rate_3C;
    u8 pad_48[0x28];
    s32 angle_70;
} BattleCutCameraSyncYawSharedState;

extern BattleCutCameraSyncYawSharedState *battle_cut_record;

void battle_cut_camera_sync_yaw(BattleCutCameraSyncYawNode *node, BattleCutCameraSyncYawNode *source)
{
    BattleCutCameraSyncYawPayload *payload = node->payload_24;
    BattleCutCameraSyncYawPayload *other = source->payload_24;
    s32 fixed;
    f32 current;
    f32 previous;

    switch (node->payload_24->action_4C->kind_06) {
    case 0x1A:
    case 0x1B:
    case 0x1C:
        fixed = 1;
        break;
    default:
        fixed = 0;
        break;
    }
    if (fixed == 1) {
        battle_cut_record->rotation_08.x = 0.0f;
        battle_cut_record->target_24.x = 0.0f;
        battle_cut_record->rate_3C.x = 0.0f;
        battle_cut_record->rotation_08.y = 0.0f;
        battle_cut_record->target_24.y = 0.0f;
        battle_cut_record->rate_3C.y = 0.0f;
        battle_cut_record->rotation_08.z = 0.0f;
        battle_cut_record->target_24.z = 0.0f;
        battle_cut_record->rate_3C.z = 0.0f;
        battle_cut_record->value_20 = 0.0f;
    } else if (payload->angle_2C != other->angle_2C) {
        current = (360.0f / 65536.0f) * (f32)other->angle_2C;
        previous = (360.0f / 65536.0f) * (f32)battle_cut_record->angle_70;
        if (current > previous) {
            battle_cut_record->target_24.y -= current - previous;
            while (battle_cut_record->target_24.y < 0.0f) {
                battle_cut_record->target_24.y += 360.0f;
            }
        } else {
            battle_cut_record->target_24.y += previous - current;
            while (battle_cut_record->target_24.y > 360.0f) {
                battle_cut_record->target_24.y -= 360.0f;
            }
        }
        payload->angle_2C = other->angle_2C;
    }
}
