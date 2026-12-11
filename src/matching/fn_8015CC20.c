typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct ScriptCmdTweenNodeAnglesInner {
    u8 pad_000[0x168];
    s16 state_168;
} ScriptCmdTweenNodeAnglesInner;

typedef struct ScriptCmdTweenNodeAnglesOuter {
    u8 pad_00[8];
    ScriptCmdTweenNodeAnglesInner *inner_08;
    u8 pad_0C[0x54];
    s32 x_60;
    s32 y_64;
    s32 z_68;
} ScriptCmdTweenNodeAnglesOuter;

typedef struct ScriptCmdTweenNodeAnglesSelf {
    u8 pad_000[0x1D8];
    ScriptCmdTweenNodeAnglesOuter *outer_1D8;
} ScriptCmdTweenNodeAnglesSelf;

typedef struct ScriptCmdTweenNodeAnglesTarget {
    u8 pad_00[0x14];
    s32 x_14;
    s32 y_18;
    s32 z_1C;
    u8 pad_20[0x0C];
    struct ScriptCmdTweenNodeAnglesTarget *child_2C;
} ScriptCmdTweenNodeAnglesTarget;

typedef struct ScriptCmdTweenNodeAnglesArg {
    u8 pad_00[0x1C];
    u32 mode_1C;
    f32 dx_20;
    f32 dy_24;
    f32 dz_28;
    f32 sx_2C;
    f32 sy_30;
    f32 sz_34;
    s32 ease_38;
    u32 count_3C;
    u32 step_40;
} ScriptCmdTweenNodeAnglesArg;

extern const f32 lbl_8034AA20;
extern const f32 lbl_8034AA30;

extern ScriptCmdTweenNodeAnglesTarget *actor_node_pose_sample_at(ScriptCmdTweenNodeAnglesInner *inner, s32 mode, f32 *first, s32 first_mode, f32 *second,
                                     s32 second_mode, s32 flag);
extern f32 easing_ratio(f32 value, f32 duration, s32 mode);

#pragma fp_contract on
s32 script_cmd_tween_node_angles(ScriptCmdTweenNodeAnglesSelf *self, ScriptCmdTweenNodeAnglesArg *arg)
{
    ScriptCmdTweenNodeAnglesOuter *outer;
    ScriptCmdTweenNodeAnglesInner *inner;
    ScriptCmdTweenNodeAnglesTarget *target;
    f32 t;
    f32 dx;
    f32 dy;
    f32 dz;

    outer = self->outer_1D8;
    inner = outer->inner_08;
    target = actor_node_pose_sample_at(inner, arg->mode_1C, 0, 0, 0, 0, 0);
    if (target == 0) {
        return 0;
    }
    if (arg->mode_1C < 1000) {
        target = target->child_2C;
    }
    switch (inner->state_168) {
    case 0:
        if (arg->count_3C <= 1) {
            target->x_14 = lbl_8034AA30 * arg->dx_20;
            target->y_18 = lbl_8034AA30 * arg->dy_24;
            target->z_1C = lbl_8034AA30 * arg->dz_28;
            if (arg->mode_1C == 0) {
                outer->x_60 = lbl_8034AA30 * arg->dx_20;
                outer->y_64 = lbl_8034AA30 * arg->dy_24;
                outer->z_68 = lbl_8034AA30 * arg->dz_28;
            }
            return 0;
        }
        arg->sx_2C = lbl_8034AA20 * (f32)target->x_14;
        arg->sy_30 = lbl_8034AA20 * (f32)target->y_18;
        arg->sz_34 = lbl_8034AA20 * (f32)target->z_1C;
        dx = arg->dx_20 - arg->sx_2C;
        dy = arg->dy_24 - arg->sy_30;
        dz = arg->dz_28 - arg->sz_34;
        arg->dx_20 = dx;
        arg->dy_24 = dy;
        arg->dz_28 = dz;
        arg->step_40 = 0;
        inner->state_168 = 1;
    case 1:
        if (++arg->step_40 == arg->count_3C) {
            target->x_14 = lbl_8034AA30 * (arg->sx_2C + arg->dx_20);
            target->y_18 = lbl_8034AA30 * (arg->sy_30 + arg->dy_24);
            target->z_1C = lbl_8034AA30 * (arg->sz_34 + arg->dz_28);
            if (arg->mode_1C == 0) {
                outer->x_60 = target->x_14;
                outer->y_64 = target->y_18;
                outer->z_68 = target->z_1C;
            }
            return 0;
        }
        t = easing_ratio((f32)arg->step_40, (f32)arg->count_3C, arg->ease_38);
        target->x_14 = lbl_8034AA30 * (arg->dx_20 * t + arg->sx_2C);
        target->y_18 = lbl_8034AA30 * (arg->dy_24 * t + arg->sy_30);
        target->z_1C = lbl_8034AA30 * (arg->dz_28 * t + arg->sz_34);
        if (arg->mode_1C == 0) {
            outer->x_60 = target->x_14;
            outer->y_64 = target->y_18;
            outer->z_68 = target->z_1C;
        }
        break;
    }
    return 1;
}
#pragma fp_contract reset
