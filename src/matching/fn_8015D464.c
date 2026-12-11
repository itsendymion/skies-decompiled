typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct ScriptCmdFadeValueDownInner {
    u8 pad_000[0x1C];
    f32 value_01C;
    u8 pad_020[0x148];
    s16 state_168;
    u8 pad_16A[0x52];
    void *resource_1BC;
} ScriptCmdFadeValueDownInner;

typedef struct ScriptCmdFadeValueDownOuter {
    u32 flags_000;
    u8 pad_004[4];
    ScriptCmdFadeValueDownInner *inner_008;
} ScriptCmdFadeValueDownOuter;

typedef struct ScriptCmdFadeValueDownSelf {
    u8 pad_000[0x1D8];
    ScriptCmdFadeValueDownOuter *outer_1D8;
} ScriptCmdFadeValueDownSelf;

typedef struct ScriptCmdFadeValueDownArg {
    u8 pad_000[0x1C];
    u32 frames_01C;
} ScriptCmdFadeValueDownArg;

extern f32 lbl_8034AA40;

extern void actor_angle_deltas_discard(ScriptCmdFadeValueDownSelf *self);
extern void collision_list_unlink(void *resource);

s32 script_cmd_fade_value_down(ScriptCmdFadeValueDownSelf *self, ScriptCmdFadeValueDownArg *arg)
{
    ScriptCmdFadeValueDownOuter *outer = self->outer_1D8;
    ScriptCmdFadeValueDownInner *inner = outer->inner_008;
    f32 amount;
    f32 limit;

    outer->flags_000 |= 0x100;
    if (arg->frames_01C == 0) {
        inner->value_01C = 0.0f;
        return 0;
    }

    switch (inner->state_168) {
    case 0:
        actor_angle_deltas_discard(self);
        collision_list_unlink(inner->resource_1BC);
        inner->resource_1BC = 0;
        inner->state_168 = 1;
    case 1:
        limit = 0.0f;
        amount = lbl_8034AA40 / arg->frames_01C;
        inner->value_01C -= amount;
        if (inner->value_01C < limit) {
            inner->value_01C = limit;
            return 0;
        }
    default:
        return 1;
    }
}
