typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct ShipGateDrawProbePoseVec3 {
    f32 x;
    f32 y;
    f32 z;
} ShipGateDrawProbePoseVec3;

typedef struct ShipGateDrawProbePoseOutput {
    f32 x;
    f32 y;
    f32 z;
    s32 rotation[3];
    u8 pad_18[0x0C];
} ShipGateDrawProbePoseOutput;

typedef struct ShipGateDrawProbePoseLink {
    u8 pad_00[0x08];
    void **entries_08;
} ShipGateDrawProbePoseLink;

typedef struct ShipGateDrawProbePoseOwner {
    u8 pad_00[0x14];
    ShipGateDrawProbePoseLink *link_14;
} ShipGateDrawProbePoseOwner;

typedef struct ShipGateDrawProbePoseActor {
    u8 pad_00[0x1C];
    f32 scale_1C;
    u8 pad_20[0x18];
    ShipGateDrawProbePoseVec3 position_38;
    u8 pad_44[0x0C];
    f32 tint_50;
    f32 tint_54;
    f32 tint_58;
    u8 pad_5C[0x58];
    ShipGateDrawProbePoseVec3 offset_B4;
    s32 angle_C0;
    s32 angle_C4;
    s32 angle_C8;
    u8 pad_CC[0x18];
    void *model_E4;
    void *animation_E8;
    u8 pad_EC[0x80];
    s16 frame_16C;
    s16 step_16E;
    u8 pad_170[0x1C];
    f32 time_18C;
    u8 pad_190[0x38];
    ShipGateDrawProbePoseOwner *owner_1C8;
} ShipGateDrawProbePoseActor;

extern s32 route_fog_draw_unlit;
extern const f32 lbl_8034A1A0;
extern const f32 lbl_8034A1A4;
extern const f32 lbl_8034A1A8;
extern const f32 lbl_8034A1AC;

extern void words_copy_block(void *, const void *, s32);
extern void follower_sample_offset(ShipGateDrawProbePoseOutput *, ShipGateDrawProbePoseActor *, void *, f32);
extern void ship_selector_event_bob_step(ShipGateDrawProbePoseActor *, void *, s32);
extern void route_object_draw_deferred_fog(void *);

void ship_gate_draw_probe_pose(ShipGateDrawProbePoseActor *actor, void *event, s32 mode)
{
    ShipGateDrawProbePoseOutput output;
    u8 saved[0x24];
    ShipGateDrawProbePoseVec3 position;
    ShipGateDrawProbePoseVec3 offset;
    ShipGateDrawProbePoseVec3 *position_view = &position;
    ShipGateDrawProbePoseVec3 *offset_view = &offset;
    s32 angleX;
    s32 angleY;
    s32 angleZ;
    void *model;
    ShipGateDrawProbePoseVec3 *pos;
    s16 frame;
    s16 step;
    s32 flag;
    f32 save_z;
    f32 save_x;
    f32 save_y;
    f32 o_z;
    f32 o_x;
    f32 o_y;
    f32 r_z;
    f32 r_x;
    f32 r_y;
    f32 scale;
    f32 y;
    f32 z;
    f32 x;
    f32 dz;
    f32 pos_z;
    f32 pos_x;
    f32 dx;
    f32 pos_y;
    f32 dy;

    model = actor->model_E4;
    if (actor->owner_1C8->link_14->entries_08 == 0) {
        return;
    }
    actor->model_E4 = actor->owner_1C8->link_14->entries_08[0];
    pos = &actor->position_38;
    save_x = pos->x;
    save_y = pos->y;
    save_z = pos->z;
    position.z = save_z;
    position.y = save_y;
    position.x = save_x;
    words_copy_block(saved, pos, 0x24);
    o_x = actor->offset_B4.x;
    o_y = actor->offset_B4.y;
    o_z = actor->offset_B4.z;
    offset.z = o_z;
    offset.y = o_y;
    offset.x = o_x;
    angleX = actor->angle_C0;
    angleY = actor->angle_C4;
    angleZ = actor->angle_C8;
    follower_sample_offset(&output, actor, actor->animation_E8, actor->time_18C);
    pos_z = actor->position_38.z;
    dz = output.z;
    pos_y = actor->position_38.y;
    dy = output.y;
    pos_x = actor->position_38.x;
    dx = output.x;
    z = pos_z + dz;
    y = pos_y + dy;
    x = pos_x + dx;
    actor->position_38.z = z;
    actor->position_38.y = y;
    actor->position_38.x = x;
    actor->offset_B4.y += lbl_8034A1A0;
    actor->tint_50 = lbl_8034A1A4;
    actor->tint_54 = lbl_8034A1A8;
    actor->tint_58 = lbl_8034A1A4;
    ship_selector_event_bob_step(actor, event, mode);
    frame = actor->frame_16C;
    step = actor->step_16E;
    actor->frame_16C = 1;
    actor->step_16E = 0;
    scale = actor->scale_1C;
    actor->scale_1C = lbl_8034A1AC;
    flag = route_fog_draw_unlit;
    route_fog_draw_unlit = 1;
    route_object_draw_deferred_fog(actor);
    actor->scale_1C = scale;
    route_fog_draw_unlit = flag;
    actor->frame_16C = frame;
    actor->step_16E = step;
    r_z = offset_view->z;
    r_y = offset_view->y;
    r_x = offset_view->x;
    actor->offset_B4.z = r_z;
    actor->offset_B4.y = r_y;
    actor->offset_B4.x = r_x;
    actor->angle_C0 = angleX;
    actor->angle_C4 = angleY;
    actor->angle_C8 = angleZ;
    words_copy_block(&actor->position_38, saved, 0x24);
    actor->position_38.z = position_view->z;
    actor->position_38.y = position_view->y;
    actor->position_38.x = position_view->x;
    actor->model_E4 = model;
}
