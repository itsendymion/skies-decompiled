typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef float f32;

typedef struct Fn8000D8FCNode Fn8000D8FCNode;
typedef struct Fn8000D8FCRecord Fn8000D8FCRecord;
typedef struct Fn8000D8FCHolder Fn8000D8FCHolder;
typedef struct Fn8000D8FCAnchor Fn8000D8FCAnchor;
typedef struct Fn8000D8FCPayload Fn8000D8FCPayload;
typedef struct Fn8000D8FCInner Fn8000D8FCInner;
typedef struct Fn8000D8FCTask Fn8000D8FCTask;
typedef struct Fn8000D8FCPose Fn8000D8FCPose;

struct Fn8000D8FCRecord {
    u8 pad_00[8];
    f32 x_08;
    f32 y_0C;
    f32 z_10;
    u8 pad_14[4];
};

struct Fn8000D8FCHolder {
    Fn8000D8FCRecord *records_00;
    u8 pad_04[4];
    f32 x_08;
    f32 y_0C;
    f32 z_10;
};

struct Fn8000D8FCNode {
    u8 pad_00[4];
    Fn8000D8FCHolder *holder_04;
    f32 position_08[3];
    u8 pad_14[0x18];
    Fn8000D8FCNode *next_2C;
};

struct Fn8000D8FCAnchor {
    Fn8000D8FCNode *node_00;
    u8 pad_04[0x18];
    f32 offset_1C[3];
    u8 pad_28[4];
    s32 heading_2C;
};

struct Fn8000D8FCPayload {
    Fn8000D8FCAnchor *anchor_00;
    s16 direction_04;
};

struct Fn8000D8FCInner {
    u8 pad_00[0x4C];
    Fn8000D8FCPayload *payload_4C;
};

struct Fn8000D8FCTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0xA];
    Fn8000D8FCInner *inner_24;
};

struct Fn8000D8FCPose {
    u8 pad_00[4];
    s32 angle_04;
    u8 pad_08[8];
};

extern const f32 lbl_80348140;
extern void battle_camera_copy_state_64(Fn8000D8FCPose *pose);

void battle_stage_heading_task(Fn8000D8FCTask *task)
{
    Fn8000D8FCPayload *payload = task->inner_24->payload_4C;
    Fn8000D8FCAnchor *anchor = payload->anchor_00;
    Fn8000D8FCNode *node = anchor->node_00;
    Fn8000D8FCNode *third = node->next_2C->next_2C;
    Fn8000D8FCHolder *holder = third->holder_04;
    Fn8000D8FCRecord *records = holder->records_00;
    Fn8000D8FCPose pose;
    f32 sum[3];
    s32 i;

    if (node == 0) {
        task->state_19 = 3;
    }

    switch (task->state_19) {
    case 0:
        for (i = 0; i < 3; i++) {
            sum[i] = anchor->offset_1C[i] + anchor->node_00->position_08[i] +
                     anchor->node_00->next_2C->position_08[i] +
                     anchor->node_00->next_2C->next_2C->position_08[i];
            if (i == 0) {
                records[0].x_08 -= third->holder_04->x_08;
                records[1].x_08 -= third->holder_04->x_08;
                records[2].x_08 -= third->holder_04->x_08;
                records[3].x_08 -= third->holder_04->x_08;
                sum[i] += third->holder_04->x_08;
                third->holder_04->x_08 = lbl_80348140;
            } else if (i == 2) {
                records[0].z_10 -= third->holder_04->z_10;
                records[1].z_10 -= third->holder_04->z_10;
                records[2].z_10 -= third->holder_04->z_10;
                records[3].z_10 -= third->holder_04->z_10;
                sum[i] += third->holder_04->z_10;
                third->holder_04->z_10 = lbl_80348140;
            }
            anchor->node_00->position_08[i] = lbl_80348140;
            anchor->node_00->next_2C->position_08[i] = lbl_80348140;
            anchor->node_00->next_2C->next_2C->position_08[i] = lbl_80348140;
            anchor->offset_1C[i] = sum[i];
        }
        task->state_19 = 1;
    case 1:
        battle_camera_copy_state_64(&pose);
        switch (payload->direction_04) {
        case 0:
            anchor->heading_2C = pose.angle_04 + 0x8000;
            break;
        case 1:
            anchor->heading_2C = pose.angle_04 + 0x4000;
            break;
        case 2:
            anchor->heading_2C = pose.angle_04;
            break;
        case 3:
            anchor->heading_2C = pose.angle_04 - 0x4000;
            break;
        }
        break;
    case 3:
        task->flags_18 |= 0x40;
        break;
    }
}
