typedef signed char s8;
typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct PutmodelExRunFrameTarget {
    u8 pad_000[0x1A0];
    s32 blocked_1A0;
} PutmodelExRunFrameTarget;

typedef struct PutmodelExRunFrameContext {
    u32 flags_00;
    u8 pad_04[0x3C];
    Vec3 position_40;
    Vec3 rotation_4C;
} PutmodelExRunFrameContext;

typedef struct PutmodelExRunFrameOwner {
    u8 pad_000[0x38];
    Vec3 position_38;
    Vec3 rotation_44;
    Vec3 scale_50;
    u8 pad_05C[0xC0];
    Vec3 base_scale_11C;
    u8 pad_128[0xB0];
    PutmodelExRunFrameTarget *target_1D8;
    u8 pad_1DC[0x1E];
    s8 pending_1FA;
    u8 pad_1FB[0x6D];
    PutmodelExRunFrameContext *context_268;
} PutmodelExRunFrameOwner;

typedef struct PutmodelExRunFrameTask {
    u8 pad_00[0x19];
    u8 state_19;
} PutmodelExRunFrameTask;

extern void effect_attach_update(PutmodelExRunFrameOwner *owner, PutmodelExRunFrameTarget *target);
extern s32 script_actor_step(PutmodelExRunFrameOwner *owner);
extern void putmodel_ex_restart_pose(PutmodelExRunFrameTask *task, PutmodelExRunFrameContext *context);
extern void putmodel_ex_step_pose(PutmodelExRunFrameOwner *owner, PutmodelExRunFrameContext *context);
extern void putmodel_ex_draw_model(PutmodelExRunFrameOwner *owner, PutmodelExRunFrameContext *context);
extern void putmodel_ex_draw_sprite(PutmodelExRunFrameOwner *owner, PutmodelExRunFrameContext *context);
extern void putmodel_ex_advance_clock(PutmodelExRunFrameOwner *owner, PutmodelExRunFrameContext *context);

void putmodel_ex_run_frame(PutmodelExRunFrameTask *task, PutmodelExRunFrameOwner *owner) {
    PutmodelExRunFrameTarget *target = owner->target_1D8;
    PutmodelExRunFrameContext *context = owner->context_268;
    Vec3 saved_rotation;
    Vec3 saved_scale;
    Vec3 saved_position;
    s32 blocked;

    if (owner->pending_1FA != 0) {
        effect_attach_update(owner, target);
    }
    script_actor_step(owner);
    if (owner->pending_1FA != 0) {
        putmodel_ex_restart_pose(task, context);
        owner->pending_1FA = 0;
    }
    putmodel_ex_step_pose(owner, context);

    if (owner->target_1D8 != 0) {
        blocked = owner->target_1D8->blocked_1A0;
    } else {
        blocked = 1;
    }
    if (blocked == 0) {
        saved_position = owner->position_38;
        saved_rotation = owner->rotation_44;
        saved_scale = owner->scale_50;
        owner->position_38 = context->position_40;
        owner->rotation_44 = context->rotation_4C;
        owner->scale_50 = owner->base_scale_11C;
        if ((context->flags_00 & 4) != 0) {
            putmodel_ex_draw_sprite(owner, context);
        } else {
            putmodel_ex_draw_model(owner, context);
        }
        owner->position_38 = saved_position;
        owner->rotation_44 = saved_rotation;
        owner->scale_50 = saved_scale;
    }

    putmodel_ex_advance_clock(owner, context);
    if ((context->flags_00 & 1) != 0) {
        task->state_19 = 1;
    }
}
