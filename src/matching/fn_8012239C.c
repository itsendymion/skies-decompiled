typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct ShipCannonEffectAnchorSetupVec3f {
    f32 x;
    f32 y;
    f32 z;
} ShipCannonEffectAnchorSetupVec3f;

typedef struct ShipCannonEffectAnchorSetupModel {
    u8 pad_00[0x38];
    u8 body_38[0x0C];
    s32 rotation_44[3];
} ShipCannonEffectAnchorSetupModel;

typedef struct ShipCannonEffectAnchorSetupTarget {
    u8 pad_00[0x38];
    ShipCannonEffectAnchorSetupVec3f position_38;
    u8 pad_44[0x136];
    u16 kind_17A;
    u8 pad_17C[0x4C];
    struct ShipCannonEffectAnchorSetupTargetLink *link_1C8;
} ShipCannonEffectAnchorSetupTarget;

typedef struct ShipCannonEffectAnchorSetupTargetLink {
    u8 pad_00[0x10];
    u8 *frame_10;
} ShipCannonEffectAnchorSetupTargetLink;

typedef struct ShipCannonEffectAnchorSetupSlot {
    u8 pad_00[0x24];
    ShipCannonEffectAnchorSetupTarget *target_24;
} ShipCannonEffectAnchorSetupSlot;

typedef struct ShipCannonEffectAnchorSetupAnchor {
    u8 pad_00[0x10];
    s32 flag_10;
} ShipCannonEffectAnchorSetupAnchor;

typedef struct ShipCannonEffectAnchorSetupContext {
    u8 pad_00[0x10];
    ShipCannonEffectAnchorSetupSlot *slot_10;
    u8 pad_14[0x54];
    ShipCannonEffectAnchorSetupAnchor anchor_68;
} ShipCannonEffectAnchorSetupContext;

typedef struct ShipCannonEffectAnchorSetupOwner {
    u8 pad_00[0x1E4];
    ShipCannonEffectAnchorSetupContext *context_1E4;
    u8 pad_1E8[0x44];
    u16 id_22C;
    u16 id_22E;
} ShipCannonEffectAnchorSetupOwner;

typedef struct ShipCannonEffectAnchorSetupObject {
    u32 flags_00;
    u8 pad_04[4];
    s32 level_08;
    u8 pad_0C[8];
    ShipCannonEffectAnchorSetupVec3f position_14;
    u8 pad_20[0x0C];
    void *body_2C;
    u8 pad_30[8];
    ShipCannonEffectAnchorSetupVec3f angles_38;
    u8 pad_44[0x20];
    u16 id_64;
    u16 id_66;
    ShipCannonEffectAnchorSetupTarget *target_68;
    ShipCannonEffectAnchorSetupModel *model_6C;
    ShipCannonEffectAnchorSetupModel *model_70;
    ShipCannonEffectAnchorSetupAnchor *anchor_74;
    void *frame_78;
} ShipCannonEffectAnchorSetupObject;

extern ShipCannonEffectAnchorSetupModel *actor_find_by_id(u32 id);
extern void script_request_queue_tag1(u16 id);
extern void ship_object_screen_extent(ShipCannonEffectAnchorSetupObject *object, ShipCannonEffectAnchorSetupOwner *owner);
extern f32 points_distance_or_zero(ShipCannonEffectAnchorSetupVec3f *a, ShipCannonEffectAnchorSetupVec3f *b);
extern s32 ship_entry_index_by_id(s32 kind);
extern void ship_lane_sample_with_facing(ShipCannonEffectAnchorSetupVec3f *angles, s32 mode, double value);
extern void point_difference(ShipCannonEffectAnchorSetupVec3f *out, const ShipCannonEffectAnchorSetupVec3f *left, const ShipCannonEffectAnchorSetupVec3f *right);
extern void angle_pitch_and_yaw_of_vector(s32 rotation[3], const ShipCannonEffectAnchorSetupVec3f *vector);
extern void ship_shot_tama01_place(ShipCannonEffectAnchorSetupObject *object, ShipCannonEffectAnchorSetupModel *model);

void ship_cannon_effect_anchor_setup(ShipCannonEffectAnchorSetupObject *object, ShipCannonEffectAnchorSetupOwner *owner)
{
    u16 id;
    ShipCannonEffectAnchorSetupTarget *target;
    s32 level;
    ShipCannonEffectAnchorSetupVec3f *position;
    ShipCannonEffectAnchorSetupVec3f *angles;
    ShipCannonEffectAnchorSetupContext *context;
    ShipCannonEffectAnchorSetupModel *model;
    ShipCannonEffectAnchorSetupVec3f delta;
    ShipCannonEffectAnchorSetupAnchor *anchor;

    context = owner->context_1E4;
    if (context == 0) {
        return;
    }
    id = owner->id_22E;
    object->id_66 = id;
    model = actor_find_by_id(id);
    object->model_70 = model;
    if (model == 0) {
        return;
    }
    id = owner->id_22C;
    object->id_64 = id;
    model = actor_find_by_id(id);
    object->model_6C = model;
    if (model == 0) {
        return;
    }
    object->body_2C = object->model_70->body_38;
    script_request_queue_tag1(id);
    anchor = &context->anchor_68;
    object->anchor_74 = anchor;
    if (anchor->flag_10 != 0) {
        object->flags_00 |= 1;
    }
    target = context->slot_10->target_24;
    object->target_68 = target;
    object->frame_78 = target->link_1C8->frame_10 + 0x3C;
    ship_object_screen_extent(object, owner);
    position = &object->position_14;
    level = (s32)(0.2f * points_distance_or_zero(&target->position_38, position) + 1.0f);
    if (level > 50) {
        level = 50;
    }
    object->level_08 = level;
    angles = &object->angles_38;
    ship_lane_sample_with_facing(angles, ship_entry_index_by_id(target->kind_17A), (f32)level);
    point_difference(&delta, angles, position);
    angle_pitch_and_yaw_of_vector(object->model_6C->rotation_44, &delta);
    ship_shot_tama01_place(object, object->model_6C);
    object->flags_00 |= 0x40000000u;
}
