typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef float f32;

typedef struct ActorApplyAnimationOffsetVector {
    f32 x;
    f32 y;
    f32 z;
} ActorApplyAnimationOffsetVector;

typedef struct ActorApplyAnimationOffsetOutput {
    ActorApplyAnimationOffsetVector position;
    s32 rotation[3];
    u8 pad_18[0x0C];
} ActorApplyAnimationOffsetOutput;

typedef struct ActorApplyAnimationOffsetTransform {
    ActorApplyAnimationOffsetVector position;
    s32 rotation[3];
    u8 pad_18[0x0C];
} ActorApplyAnimationOffsetTransform;

typedef struct ActorApplyAnimationOffsetBackup {
    ActorApplyAnimationOffsetVector offset;
    ActorApplyAnimationOffsetVector *saved_offset;
    ActorApplyAnimationOffsetTransform transform;
} ActorApplyAnimationOffsetBackup;

typedef struct ActorApplyAnimationOffsetObject {
    u8 pad_000[0x38];
    ActorApplyAnimationOffsetTransform transform_38;
    u8 pad_05C[0x58];
    ActorApplyAnimationOffsetVector offset_B4;
    s32 turn_C0[3];
    u8 pad_0CC[0x18];
    void *animation_E4;
    void *context_E8;
    u8 pad_0EC[0x80];
    s16 mode_16C;
    s16 phase_16E;
    u8 pad_170[0x1C];
    f32 frame_18C;
} ActorApplyAnimationOffsetObject;

extern void words_copy_block(void *destination, const void *source, s32 size);
extern void follower_sample_offset(ActorApplyAnimationOffsetOutput *output, ActorApplyAnimationOffsetObject *object, void *context, f32 frame);
extern void route_object_draw_deferred_fog(ActorApplyAnimationOffsetObject *object);

void actor_apply_animation_offset(ActorApplyAnimationOffsetObject *object)
{
    ActorApplyAnimationOffsetOutput output;
    ActorApplyAnimationOffsetVector offset;
    ActorApplyAnimationOffsetVector *saved_offset;
    ActorApplyAnimationOffsetTransform saved;
    f32 x;
    f32 y;
    f32 z;
    f32 out_z;
    f32 pos_z;
    f32 pos_x;
    f32 pos_y;
    f32 out_x;
    f32 out_y;
    s32 turn_x;
    s32 turn_y;
    s32 turn_z;
    void *animation;
    s16 mode;
    s16 phase;

    if (object == 0) {
        return;
    }
    animation = object->animation_E4;
    if (animation == 0) {
        return;
    }
    words_copy_block(&saved, &object->transform_38, sizeof(saved));
    saved_offset = &offset;
    x = object->offset_B4.x;
    y = object->offset_B4.y;
    saved_offset->y = y;
    saved_offset->z = object->offset_B4.z;
    saved_offset->x = x;
    turn_x = object->turn_C0[0];
    turn_y = object->turn_C0[1];
    turn_z = object->turn_C0[2];
    follower_sample_offset(&output, object, object->context_E8, object->frame_18C);
    pos_z = object->transform_38.position.z;
    out_z = output.position.z;
    pos_x = object->transform_38.position.x;
    pos_y = object->transform_38.position.y;
    out_x = output.position.x;
    out_y = output.position.y;
    z = pos_z + out_z;
    y = pos_y + out_y;
    x = pos_x + out_x;
    object->transform_38.position.z = z;
    object->transform_38.position.y = y;
    object->transform_38.position.x = x;
    object->transform_38.rotation[0] += output.rotation[0];
    object->transform_38.rotation[1] += output.rotation[1];
    object->transform_38.rotation[2] += output.rotation[2];
    mode = object->mode_16C;
    phase = object->phase_16E;
    object->mode_16C = 1;
    object->phase_16E = 0;
    route_object_draw_deferred_fog(object);
    object->mode_16C = mode;
    object->phase_16E = phase;
    z = saved_offset->z;
    y = saved_offset->y;
    x = saved_offset->x;
    object->offset_B4.z = z;
    object->offset_B4.y = y;
    object->offset_B4.x = x;
    object->turn_C0[0] = turn_x;
    object->turn_C0[1] = turn_y;
    object->turn_C0[2] = turn_z;
    words_copy_block(&object->transform_38, &saved, sizeof(saved));
    object->animation_E4 = animation;
}
