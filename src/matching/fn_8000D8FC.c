typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef float f32;

typedef struct BattleStageHeadingTaskNode BattleStageHeadingTaskNode;
typedef struct BattleStageHeadingTaskRecord BattleStageHeadingTaskRecord;
typedef struct BattleStageHeadingTaskHolder BattleStageHeadingTaskHolder;
typedef struct BattleStageHeadingTaskAnchor BattleStageHeadingTaskAnchor;
typedef struct BattleStageHeadingTaskPayload BattleStageHeadingTaskPayload;
typedef struct BattleStageHeadingTaskInner BattleStageHeadingTaskInner;
typedef struct BattleStageHeadingTaskTask BattleStageHeadingTaskTask;
typedef struct BattleStageHeadingTaskPose BattleStageHeadingTaskPose;

struct BattleStageHeadingTaskRecord {
    u8 pad_00[8];
    f32 x_08;
    f32 y_0C;
    f32 z_10;
    u8 pad_14[4];
};

struct BattleStageHeadingTaskHolder {
    BattleStageHeadingTaskRecord *records_00;
    u8 pad_04[4];
    f32 x_08;
    f32 y_0C;
    f32 z_10;
};

struct BattleStageHeadingTaskNode {
    u8 pad_00[4];
    BattleStageHeadingTaskHolder *holder_04;
    f32 position_08[3];
    u8 pad_14[0x18];
    BattleStageHeadingTaskNode *next_2C;
};

struct BattleStageHeadingTaskAnchor {
    BattleStageHeadingTaskNode *node_00;
    u8 pad_04[0x18];
    f32 offset_1C[3];
    u8 pad_28[4];
    s32 heading_2C;
};

struct BattleStageHeadingTaskPayload {
    BattleStageHeadingTaskAnchor *anchor_00;
    s16 direction_04;
};

struct BattleStageHeadingTaskInner {
    u8 pad_00[0x4C];
    BattleStageHeadingTaskPayload *payload_4C;
};

struct BattleStageHeadingTaskTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0xA];
    BattleStageHeadingTaskInner *inner_24;
};

struct BattleStageHeadingTaskPose {
    u8 pad_00[4];
    s32 angle_04;
    u8 pad_08[8];
};

extern const f32 lbl_80348140;
extern void battle_camera_copy_state_64(BattleStageHeadingTaskPose *pose);

void battle_stage_heading_task(BattleStageHeadingTaskTask *task)
{
    BattleStageHeadingTaskPayload *payload = task->inner_24->payload_4C;
    BattleStageHeadingTaskAnchor *anchor = payload->anchor_00;
    BattleStageHeadingTaskNode *node = anchor->node_00;
    BattleStageHeadingTaskNode *third = node->next_2C->next_2C;
    BattleStageHeadingTaskHolder *holder = third->holder_04;
    BattleStageHeadingTaskRecord *records = holder->records_00;
    BattleStageHeadingTaskPose pose;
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
